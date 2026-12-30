#ifndef REC_H
#define REC_H
#include "polygon.h"

class Rectangle : public Polygon {
    public:
    Rectangle(Point* v) : Polygon(4, v) {};
    double area() const;
    double perimeter() const;
};

#endif