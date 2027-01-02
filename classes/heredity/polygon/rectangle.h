#ifndef REC_H
#define REC_H
#include "polygon.h"

class Rectangle : public Polygon {
    public:
    Rectangle(const Point* v) : Polygon(4, v) {};
    double area() const override;
    double perimeter() const override;
};

#endif