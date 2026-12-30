#include "rectangle.h"

double Rectangle::area() const {
    double base = Point::distance(pp[0], pp[1]);
    double height = Point::distance(pp[1], pp[2]);

    return base * height;
}

double Rectangle::perimeter() const {
    double base = Point::distance(pp[0], pp[1]);
    double height = Point::distance(pp[1], pp[2]);

    return (base + height) * 2;
}