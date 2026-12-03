#include <iostream>

//По void укзателям

//Естественно в c++ лучше использовать шаблоны, а не войд указатели, это и безопаснее и проще и красивее. Но, просто чтобы знать что такое войд указатели, вот он кусок кода
namespace stdk{//круто создаём свой namespace
    void swap(void* a, void* b, size_t byte_size){
        char* first_byte_a = (char*)a;
        char* first_byte_b = (char*)b;

        for(size_t i = 0; i < byte_size; i++){
            char tmp = *first_byte_a;
            *first_byte_a = *first_byte_b;
            *first_byte_b = tmp;

            first_byte_a++;
            first_byte_b++;
        }
    }

    int comp_int(const void* first, const void* second){
        int a = *((const int*)first);
        int b = *((const int*)second);

        return (a > b) ? 1 : -1;

    }

    void my_sort(void* base, size_t n, size_t size, int (*cmp)(const void*, const void*)){ //начало массива в памяти, количество элементов, размер одного элемента, функция компаратор
        char* base_fisrt = (char*)base;
        
        char* current_elem = base_fisrt;

        for(int i = 0; i < (int)n; i++){
            current_elem = base_fisrt;
            for(int j = 0; j < (int)n - 1; j++){
                char* next_elem = current_elem + size;

                if(cmp((void*)current_elem, (void*)next_elem) == 1){
                    swap((void*)current_elem, (void*)next_elem, size);
                }
                current_elem = current_elem + size;
            }
        }

    }
}


//По конструкторам в структурках
struct GameConfig{
    const int id_;
    int volume_;
    bool fullscreen_;

    void print() const
    {
        std::cout << "Config [ID: " << id_ << ", Volume: " << volume_ << ", FullScreen: " << fullscreen_ << "]" << std::endl;
    }

    GameConfig() : id_(0), volume_(50), fullscreen_(false) {}//Дефолтный конструктор когда передаём нихуя значений

    GameConfig(int id, int volume, bool fullscreen) : id_((const int)id), volume_(volume), fullscreen_(fullscreen) {} // Список инициализации для настройки всех значений

    explicit GameConfig(int volume) : id_(0), volume_(volume), fullscreen_(false) {} //explicit защитит от неявного преобразования типов, ну без него код внатуре уродливый типа GameConfig cfg = 50;
};

int main(){
//Всю написанную выше лабуду вызывать тута
	GameConfig cfg(23, 100, true);
	cfg.print();
    
    return 0;    
}
