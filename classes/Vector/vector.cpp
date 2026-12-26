#include <iostream>
#include "vector.h"

Vector::Vector(int s, int init) : arr(s==0 ? nullptr : new int[s]), size(s) {
    if(size>0) {
        for(int i=0; i<size; i++)
            arr[i]=init;
    }
}

Vector::Vector(const Vector& v)
    : arr(v.size > 0 ? new int[v.size] : nullptr), size(v.size) {
    for(int i=0; i<size; i++)
        arr[i] = v[i];
}

Vector::~Vector(){
    if(arr){
        delete[] arr;
    }
}

Vector& Vector::operator=(const Vector& v){
    if(this != &v){
        delete[] arr;
        size = v.size;
        arr = size>0 ? new int[size] : nullptr;
        for(int i=0; i<size; i++){
            arr[i] = v.arr[i];
        }
    }

    return *this;
}

Vector& Vector::append(const Vector& v) {
    if(v.size != 0){
        int newSize = size + v.size;

        int* aux = new int[newSize];
        for(int i = 0; i < size; i++) aux[i] = arr[i];
        for(int i = 0; i < v.size; i++) aux[size + i] = v.arr[i];

        delete[] arr;
        arr = aux;
        size = newSize;
    }

    return *this;
}

Vector Vector::operator+(const Vector& v) const {
    Vector aux(*this);
    aux.append(v);
    return aux;
}

int Vector::getSize() const {
    return size;
}

bool Vector::operator==(const Vector& v) const {
    if(this == &v) return true;
    if(size != v.size) return false;

    for(int i=0; i<size; i++) {
        if(arr[i] != v.arr[i])
            return false;
    }

    return true;
}

int& Vector::operator[](int i) const {
    return *(arr+i);
}

std::ostream& operator<<(std::ostream& os, const Vector& v){
    os << "[";

    for(int i=0; i<v.getSize(); i++){
        os << v[i];
        if(i!=v.getSize()-1){
            os<<",";
        }
    }

    os<<"]";

    return os;
}
