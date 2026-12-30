#include "quadrato.h"

double Quadrato::perimeter() const {
    double lato = Point::distance(pp[0], pp[1]);

    return lato * 4;
}

double Quadrato::area() const {
    double lato = Point::distance(pp[0], pp[1]);

    return lato * lato;
}