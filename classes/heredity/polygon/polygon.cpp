#include "polygon.h"
#include <cmath>

Polygon::Polygon(unsigned int size, const Point* v)
    : numVertex(size), pp(size == 0 ? nullptr : new Point[size]) {
    for (unsigned int i = 0; i < numVertex; ++i) {
        pp[i] = v[i];
    }
}

Polygon::Polygon(const Polygon& pol)
    : numVertex(pol.numVertex),
      pp(pol.numVertex == 0 ? nullptr : new Point[pol.numVertex]) {
    for (unsigned int i = 0; i < numVertex; ++i) {
        pp[i] = pol.pp[i];
    }
}

Polygon::~Polygon() {
    delete[] pp;
}

Polygon& Polygon::operator=(const Polygon& pol) {
    if(this == &pol) return *this;

    Point* newPP = pol.numVertex == 0 ? nullptr : new Point[pol.numVertex];

    for(unsigned int i=0; i<pol.numVertex; i++) {
        newPP[i] = pol.pp[i];
    }

    delete[] pp;
    pp = newPP;
    numVertex = pol.numVertex;

    return *this;
}

double Point::distance(const Point& p1, const Point& p2) {
    double dx = p1.x-p2.x;
    double dy = p1.y-p2.y;

    return std::sqrt((dx*dx) + (dy*dy));
}

double Polygon::perimeter() const {
    double tot = 0.0;

    if(numVertex < 2) {
        return 0.0;
    }

    for(unsigned int i=0; i<numVertex; i++){
        unsigned int next = (i+1) % numVertex;
        tot += Point::distance(pp[i], pp[next]);
    }

    return tot;
}