#ifndef BOLLETTA_H
#define BOLLETTA_H
#include "telefonata.h"

class Bolletta {
    private:
        class Nodo {
            public: 
                Nodo();
                Nodo(const Telefonata&, Nodo*);
                Telefonata info;
                Nodo* next;
        };
        Nodo* first;
    public:
        Bolletta();
        bool Vuota() const;
        void aggiungiTelefonata(const Telefonata&);
        void rimuoviTelefonata(const Telefonata&);
        Telefonata estraiUna();
};

#endif