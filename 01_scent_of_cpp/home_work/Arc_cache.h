#ifndef ARC_CACHE_H
#define ARC_CACHE_H

#include <list>
#include <algorithm>

struct ARC_cache{
private:    
    int capacity_;
    int p_;

    std::list<int> t1_;
    std::list<int> t2_;
    std::list<int> b1_;
    std::list<int> b2_;

    void push_b2_(int size){
        b2_.push_front(t2_.back());
        t2_.pop_back();// вытесняем из t2 в b2 для баланса размеров
        if(size > capacity_){
            if (!b2_.empty()) b2_.pop_back();// вытесняем из b2 если размер списков превышает размер самого выделенного на призраокв места(в моём случае весь размер кэша)
        }
    }

    void push_b1_(int size){
        b1_.push_front(t1_.back());
        t1_.pop_back();// вытесняем из t1 в b1 для баланса размеров
        if(size > capacity_){
            if (!b1_.empty()) b1_.pop_back();// вытесняем из b1 если размер списков превышает размер самого самого выделенного на призраков места(в моём случае весь размер кэша)
        }
    }

    void replace_(){
        int ghost_lists_size = b1_.size() + b2_.size();
        if (t1_.size() > p_){            
            push_b1_(ghost_lists_size);
        }
        else{
            push_b2_(ghost_lists_size);
        }

    }
public:
    int request(int elem){
        auto it_t1 = std::find(t1_.begin(), t1_.end(), elem);// итератор на этот элемент в t1
        auto it_t2 = std::find(t2_.begin(), t2_.end(), elem);// итератор на этот элемент в t2
        auto it_b1 = std::find(b1_.begin(), b1_.end(), elem);// итератор на этот элемент в b1
        auto it_b2 = std::find(b2_.begin(), b2_.end(), elem);// итератор на этот элемент в b2

        if(it_t1 != t1_.end()){//Если найден в t1
            t1_.erase(it_t1);//убираем из t1(то есть уменьшаем его размер на 1)
            t2_.push_front(elem);// увеличиваем размер t2 пуша элементу туда
            
            return 1; //HIT
        }
        else if(it_t2 != t2_.end()){//Если найден в t2
            t2_.erase(it_t2);
            t2_.push_front(elem);//Удалаяем элемент и вставляем его в начало таким образом сдвигая какой-нибудь другой назад

            return 1; //HIT
        }
        else if(it_b1 != b1_.end()){//Если найден в b1
            p_++;
            replace_();
            
            b1_.erase(it_b1);
            t2_.push_front(elem);//Перемещаем из b1 в t2!!!!!!    
        }
        else if(it_b2 != b2_.end()){//Если найден в b2
            p_--;
            replace_();

            b2_.erase(it_b2);
            t2_.push_front(elem);//вытесняем из b2 в t2   
        }
        else{
            if(t1_.size() + t2_.size() == capacity_){//Если размер всего кэша стал больше заданного
                replace_();
                t1_.push_front(elem);
            }  
            else{
                t1_.push_front(elem);
            }
        }

        return 0;
    }

    ARC_cache(int capacity, int p) : capacity_(capacity), p_(p) {}
    
};

#endif