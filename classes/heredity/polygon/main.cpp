#include <iostream>
#include "polygon.h"
#include "rectangle.h"

int main(void) {
    Point rettangolo[] = {
      Point(0, 0),
      Point(4, 0),
      Point(4, 3),
      Point(0, 3)
    };

    //Polygon retPol(4, rettangolo); polygon is abstract, i cannot use it

    Polygon* rettangle = new Rectangle(rettangolo);

    std::cout << rettangle->perimeter() << "\n" << std::endl;
    std::cout << Point::distance(rettangolo[1], rettangolo[2]) << "\n" << std::endl;
}