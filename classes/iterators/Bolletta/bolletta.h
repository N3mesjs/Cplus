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
        class Iterator {
            friend class Bolletta;
            private:
                Bolletta::Nodo* ptr;
            public:
                bool operator==(const Iterator&) const;
                bool operator!=(const Iterator&) const ;
                Iterator& operator++(); //++it
                Iterator operator++(int); //it++
        }

        Bolletta();
        Bolletta(const Bolletta&);
        ~Bolletta();
        bool Vuota() const;
        void aggiungiTelefonata(const Telefonata&);
        void rimuoviTelefonata(const Telefonata&);
        Telefonata estraiUna();

        Bolletta& operator=(const Bolletta&);

        Iterator begin() const;
        Iteratod end() const;
        telefonata& operator[](const Iterator&) const;
};

#endif