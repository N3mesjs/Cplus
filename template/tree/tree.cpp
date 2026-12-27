#include "tree.h"
#include <cassert>
#include <iostream>

int main() {
    // Costruttore di default e search su albero vuoto.
    Tree<int> vuoto;
    assert(!vuoto.search(10));

    // Insert e search.
    Tree<int> albero;
    albero.insert(10);
    assert(albero.search(10));
    assert(!albero.search(99));

    albero.insert(20);
    assert(albero.search(20));
    assert(albero.search(10));

    // Costruttore di copia: modificare la copia non deve cambiare l'originale.
    Tree<int> copia(albero);
    assert(copia.search(10));
    assert(copia.search(20));
    copia.insert(30);
    assert(copia.search(30));
    assert(!albero.search(30));

    // Operatore di assegnamento: anche qui la copia deve essere indipendente.
    Tree<int> assegnato;
    assegnato.insert(-1);
    assegnato = albero;
    assert(assegnato.search(10));
    assert(assegnato.search(20));
    assert(!assegnato.search(-1));
    assegnato.insert(40);
    assert(assegnato.search(40));
    assert(!albero.search(40));

    // Operatore di output.
    std::cout << "Albero originale: " << albero << '\n';
    std::cout << "Copia modificata: " << copia << '\n';
    std::cout << "Assegnato modificato: " << assegnato << '\n';
    std::cout << "Tutti i controlli disponibili sono passati.\n";
}
