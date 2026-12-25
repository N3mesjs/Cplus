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

        static Nodo* Copia(Nodo*);
        static void Distruggi(Nodo*);
    public:
        Bolletta();
        Bolletta(const Bolletta&);
        bool Vuota() const;
        void aggiungiTelefonata(const Telefonata&);
        void rimuoviTelefonata(const Telefonata&);
        Telefonata estraiUna();

        Bolletta& operator=(const Bolletta&);
};

#endif