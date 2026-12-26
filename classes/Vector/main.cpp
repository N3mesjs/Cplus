#include "vector.h"
#include <iostream>

int main() {
    // Costruttore: crea 3 elementi inizializzati a 4.
    Vector a(3, 4);
    a[1] = 9; // operator[] consente anche di modificare un elemento.
    std::cout << "a = " << a << " (size: " << a.getSize() << ")\n";

    // Costruttore di copia.
    Vector copia(a);
    std::cout << "copia di a = " << copia << '\n';
    std::cout << "a == copia? " << (a == copia ? "si" : "no") << '\n';

    // Costruttore normale con valori diversi.
    Vector b(2, 7);
    b[1] = 8;
    std::cout << "b = " << b << '\n';
    std::cout << "a == b? " << (a == b ? "si" : "no") << '\n';

    // operator+ crea un nuovo Vector concatenato, senza cambiare a.
    Vector concatenato = a + b;
    std::cout << "a + b = " << concatenato << '\n';

    // append modifica il Vector su cui viene chiamato.
    a.append(b);
    std::cout << "a dopo append(b) = " << a
              << " (size: " << a.getSize() << ")\n";

    // Assegnamento: rimpiazza il contenuto di copia con quello di b.
    copia = b;
    std::cout << "copia dopo copia = b: " << copia << '\n';
    std::cout << "copia == b? " << (copia == b ? "si" : "no") << '\n';

    return 0;
}
