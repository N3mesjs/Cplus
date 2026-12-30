#include <iostream>
#include "polygon.h"

int main(void) {
    Point rettangolo[] = {
      Point(0, 0),
      Point(4, 0),
      Point(4, 3),
      Point(0, 3)
    };

    Polygon retPol(4, rettangolo);

    std::cout << retPol.perimeter() << "\n" << std::endl;
    std::cout << Point::distance(rettangolo[1], rettangolo[2]) << "\n" << std::endl;
}