#ifndef QUAD_H
#define QUAD_H
#include "rectangle.h"

class Quadrato : public Rectangle {
    public:
    Quadrato(const Point* v) : Rectangle(v) {};

    double perimeter() const override;
    double area() const override;
};

#endif