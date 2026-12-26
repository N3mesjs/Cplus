#ifndef MAIN_H
#define MAIN_H
#include <iostream>

template <class T>
T min(T a, T b) {
    return a < b ? a : b;
}

/*
template <class T, int size>
void stampa(T (a&)[size]){
    for(int i=0; i<size; i++){
        std::cout << a[i] << "\n";
    }
}
*/

#endif