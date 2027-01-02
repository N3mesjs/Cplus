#ifndef POL_H
#define POL_H

class Point {
private:
    double x, y;
public:
    Point() : x(0), y(0) {}
    Point(double a, double b) : x(a), y(b) {}
    static double distance(const Point&, const Point&);
};

class Polygon {
protected:
    unsigned int numVertex;
    Point* pp; //start of the array of points

public:
    Polygon(unsigned int size, const Point* v);
    virtual ~Polygon(); // Compiler will always call this and if there is an overriden version also
    Polygon(const Polygon&);
    Polygon& operator=(const Polygon&);
    virtual double perimeter() const = 0; //declared as abstract class
    virtual double area() const =0;
};


#endif
