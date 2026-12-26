#include "bolletta.h"
#include <iostream>

int main() {
    Bolletta bolletta;

    // Inserimento in testa: l'ordine di visita sarà inverso.
    bolletta.aggiungiTelefonata(Telefonata(Orario(9, 15), Orario(9, 22), 333123456));
    bolletta.aggiungiTelefonata(Telefonata(Orario(10, 5), Orario(10, 18), 339987654));
    bolletta.aggiungiTelefonata(Telefonata(Orario(14, 30), Orario(14, 42), 320555111));

    std::cout << "Telefonate nella bolletta:\n";
    for (Bolletta::Iterator it = bolletta.begin(); it != bolletta.end(); ++it) {
        // *it restituisce la Telefonata; -> permette di chiamarne i metodi.
        std::cout << *it << '\n';
        std::cout << "Numero via ->: " << it->Numero() << '\n';
        std::cout << "Numero via []: " << bolletta[it].Numero() << "\n\n";
    }

    // Rimozione di una telefonata: deve coincidere con tutti i suoi dati.
    Telefonata daRimuovere(Orario(10, 5), Orario(10, 18), 339987654);
    bolletta.rimuoviTelefonata(daRimuovere);

    std::cout << "Dopo la rimozione:\n";
    for (Bolletta::Iterator it = bolletta.begin(); it != bolletta.end(); it++) {
        std::cout << *it << '\n';
    }

    // Copia della bolletta, per mostrare costruttore di copia e assegnamento.
    Bolletta copia(bolletta);
    Bolletta assegnata;
    assegnata = copia;

    std::cout << "\nCopia assegnata:\n";
    for (Bolletta::Iterator it = assegnata.begin(); it != assegnata.end(); ++it) {
        std::cout << *it << '\n';
    }

    return 0;
}
