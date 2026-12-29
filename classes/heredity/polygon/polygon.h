#ifndef POL_H
#define POL_H

class Point {
    private:
    double x, y;
    public:
    Point(double a, double b) : x(a), y(b) {};
    static double distance(const Point&, const Point&);
}

class Polygon {
    protected:
    unsigned int numVertex;
    Point* pp; //start of the array of points

    public:
    Polygon(unsigned int size, const Point* v) : numVertex(size), pp(v) {};
    ~Polygon();
    Polygon(const Polygon&);
    Polygon& operator=(const Polygon&);
    double perimeter() const;
}


#endif