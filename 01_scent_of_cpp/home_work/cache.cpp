#include <list>
#include <algorithm>
#include <iostream>

struct ARC_cache{
    int capacity_;
    
    std::list<int> t1_;
    std::list<int> t2_;
    std::list<int> b1_;
    std::list<int> b2_;

    void push_b2(int size){
        if (t2_.empty()) push_b1(size); // ← ЗАЩИТА ОТ SEGFAULT
        b2_.push_front(t2_.back());
        t2_.pop_back();// вытесняем из t2 в b2 для баланса размеров
        if(size > capacity_){
            if (!b2_.empty()) b2_.pop_back();// вытесняем из b2 если размер списков превышает размер самого кэша
        }
    }

    void push_b1(int size){
        if (t1_.empty()) push_b2(size); // ← ЗАЩИТА ОТ SEGFAULT
        b1_.push_front(t1_.back());
        t1_.pop_back();// вытесняем из t1 в b1 для баланса размеров
        if(size > capacity_){
            if (!b1_.empty()) b1_.pop_back();// вытесняем из b1 если размер списков превышает размер самого кэша
        }
    }
    int request(int elem){
        auto it_t1 = std::find(t1_.begin(), t1_.end(), elem);// итератор на этот элемент в t1
        auto it_t2 = std::find(t2_.begin(), t2_.end(), elem);// итератора на этот элемент в t2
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
            b1_.erase(it_b1);
            t1_.push_front(elem);//Перемещаем из b1 в t1
            int ghost_lists_size = b1_.size() + b2_.size();
            push_b2(ghost_lists_size);

            return 0;
            
        }
        else if(it_b2 != b2_.end()){//Если найден в b2
            b2_.erase(it_b2);
            t2_.push_front(elem);//вытесняем из b2 в t2
            int ghost_lists_size = b1_.size() + b2_.size();
            push_b1(ghost_lists_size);

            return 0;
        }
         
        else{
            t1_.push_front(elem);
            if(t1_.size() + t2_.size() > capacity_){//Если размер всего кэша стал больше заданного
                int ghost_lists_size = b1_.size() + b2_.size();
                
                push_b1(ghost_lists_size);
                
            }  

            return 0;
        }
    }

    ARC_cache(int capacity) : capacity_(capacity) {}
    
};


int main(){

    ARC_cache cache(2);

    int arr[10] = {1,1,1,1};

    int result = 0;

    for (int i = 0; i < 4; i++)
    {
        
        result += cache.request(arr[i]);
    }
    
    std::cout << result << std::endl;
    return 0;
}