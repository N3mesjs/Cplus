#include "bolletta.h"
#include <iostream>

Bolletta::Nodo::Nodo() : next(0) {} // 0 opppure NULL oppure nullptr
Bolletta::Nodo::Nodo(const Telefonata& t, Nodo *n) 
    : info(t), next(n) {}

Bolletta::Bolletta() : first(0) {}
Bolletta::Bolletta(const Bolletta& b) : first(Copia(b.first)){
    //first = Copia(b.first);
}

bool Bolletta::Vuota() const {
    return first == 0;
}

void Bolletta::aggiungiTelefonata(const Telefonata& t) {
    first = new Nodo(t, first);
}

void Bolletta::rimuoviTelefonata(const Telefonata& t){
    Nodo* p = first, *prec = nullptr;

    while(p && !(p->info == t)){
        prec = p;
        p = p->next;
    }

    if(p) {
        if(prec == nullptr){
            first = p->next;
        } else {
            prec->next = p->next;
        }
        delete p;
    }
}

Telefonata Bolletta::estraiUna() {
    //Precondition: Vuota != true
    Nodo* p = first;
    first = first->next;
    Telefonata aux = p->info;
    delete p;
    return aux;
}

Bolletta::Nodo* Bolletta::Copia(const Nodo* ptr){
    if(!ptr) return nullptr;
    else return new Nodo(ptr->info, Copia(ptr->next));
}

void Bolletta::Distruggi(const Nodo* ptr){
    if(!ptr) return;
    else {
        distruggi(ptr->next);
        delete ptr;
    }
}

Bolletta& operator=(const Bolletta& y) {
    if(this != &y){
        Distruggi(first);
        first = copia(y.first);
    }

    return *this;
}