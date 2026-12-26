#include "main.h"
#include <iostream>

int main(void) {
    int i = 4, j = 7, k;

    k = min<int>(i,j);

    std::cout << "min between " << i << ", " << j << ": " << k << "\n";

    int a[5] = {1,2,3,4,5};

    stampa(a);
    return 0;
}