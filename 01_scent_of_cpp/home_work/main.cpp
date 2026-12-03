#include "Arc_cache.h"

#include <iostream>

int main(){

    ARC_cache cache(5, 2);

    int arr[10] = {1, 2, 3, 1, 4, 2, 5, 1, 6, 2};
    int result = 0;

    for (int i = 0; i < 10; i++) {
        result += cache.request(arr[i]);
    }
    
    std::cout << "Total hits: " << result << std::endl;

    return 0;
}

