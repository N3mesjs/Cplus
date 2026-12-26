#ifndef BOLLETTA_H
#define BOLLETTA_H
#include "telefonata.h"

class Bolletta {
    private:
        class Nodo {
            public: 
                Nodo();
                Nodo(const Telefonata&, Nodo*);
                ~Nodo();
                
                Telefonata info;
                Nodo* next;
        };
        Nodo* first;

        static Nodo* Copia(const Nodo*);
        static void Distruggi(Nodo*);
    public:
        Bolletta();
        Bolletta(const Bolletta&);
        ~Bolletta();
        bool Vuota() const;
        void aggiungiTelefonata(const Telefonata&);
        void rimuoviTelefonata(const Telefonata&);
        Telefonata estraiUna();

        Bolletta& operator=(const Bolletta&);
};

#endif