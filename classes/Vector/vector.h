#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>

class Vector{
    private:
        int* arr;
        int size;

    public:
        Vector(int, int);
        Vector(const Vector&);
        ~Vector();

        Vector& operator=(const Vector&);
        Vector operator+(const Vector&) const;
        Vector& append(const Vector&);
        int& operator[](int) const;
        bool operator==(const Vector&) const;
        int getSize() const; 
};

std::ostream& operator<<(std::ostream&, const Vector&);

#endif
