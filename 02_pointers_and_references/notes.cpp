#include <iostream>
//lvalue ссылки

//пара заданий от иишки сперва на освежение памяти по указателям и ссылкам
void swap_refs(int& a, int& b){
    int tmp;
    tmp = a;
    a = b;
    b = tmp; 
}

void swap_ptrs(int* a, int* b){
    int tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}
const int& find_max(const int* arr, size_t size){
    int max_in = 0;

    for (size_t i = 0; i < size; i++)
    {
        if(arr[i] > arr[max_in]){
            max_in = i;
        }
    }

    const int& max2 = arr[max_in];

    return max2;
    
}
void reverse(int* arr, size_t size){
    int* left = arr;
    int* right = arr + size - 1;

    while(left < right){
        swap_ptrs(left, right);
        left++;
        right--;
    } 
}
//окей, 5 минут на решение каждой задачки, вроде всё помню

int main(){
    int a[5] = {1, 2, 3, 4, 5};

    reverse(a, 5);

    for (size_t i = 0; i < 5; i++)
    {
        std::cout << a[i] << std::endl;
    }
    

    return 0;
}