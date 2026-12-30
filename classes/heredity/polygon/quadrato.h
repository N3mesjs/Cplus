#ifndef QUAD_H
#define QUAD_H
#include "rectangle.h"

class Quadrato : public Rectangle {
    public:
    Quadrato(Point* v) : Rectangle(v) {};

    double perimeter() const;
    double area() const;
};