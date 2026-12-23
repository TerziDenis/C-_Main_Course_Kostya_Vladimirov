/*Пара иишных задачек по теме пятой лекции*/
#include <iostream>


class Buffer {
    int* data_;
    size_t size_;

    public:
        Buffer(size_t n) : data_(new int[n]), size_(n) {
            for (size_t i = 0; i < n; ++i) data_[i] = static_cast<int>(i);
        }
        ~Buffer() { delete[] data_; }
        
        Buffer(Buffer&& other) : data_(other.data_), size_(other.size_) {
            other.data_ = nullptr;
            other.size_ = 0;
        }

        Buffer& operator= (Buffer&& other){
            if(&other == this) return *this;
            
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;

            return *this;
        }
};



/*Задание написать свою move-семантику для класса 

Изначально в задании вообще не было присваивающего конструктора и оператора, написать эти две вещи и было заданием
Вроде справился*/


int main(){
    
    return 0;      
}


