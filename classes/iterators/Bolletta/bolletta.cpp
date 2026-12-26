#include "bolletta.h"
#include "telefonata.h"
#include <iostream>

Bolletta::Nodo::Nodo(const Telefonata& t, Nodo *n) 
    : info(t), next(n) {}

Bolletta::Nodo::~Nodo(){
    if(next != nullptr) delete next;
}

Bolletta::Bolletta() : first(0) {}
Bolletta::Bolletta(const Bolletta& b) : first(Copia(b.first)){
    //first = Copia(b.first);
}

Bolletta::~Bolletta() {
    if(first) delete first;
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
        p->next = nullptr;
        delete p;
    }
}

Telefonata Bolletta::estraiUna() {
    //Precondition: Vuota != true
    Nodo* p = first;
    first = first->next;
    Telefonata aux = p->info;
    p->next = nullptr;
    delete p;
    return aux;
}

Bolletta::Nodo* Bolletta::Copia(const Nodo* ptr){
    if(!ptr) return nullptr;
    else return new Nodo(ptr->info, Copia(ptr->next));
}

void Bolletta::Distruggi(Nodo* ptr){
    /*if(!ptr) return;
    else {
        Distruggi(ptr->next);
        delete ptr;
    }*/
    delete ptr;
}

Bolletta& Bolletta::operator=(const Bolletta& y) {
    if(this != &y){
        Distruggi(first);
        first = Copia(y.first);
    }

    return *this;
}

//Iterator methods
bool Bolletta::Iterator::operator==(const Bolletta::Iterator& it) const {
    return ptr == it.ptr;
}

bool Bolletta::Iterator::operator!=(const Bolletta::Iterator& it) const {
    return ptr != it.ptr;
}

Bolletta::Iterator& Bolletta::Iterator::operator++() {
    if(ptr) ptr = ptr->next;

    return *this;
}

Bolletta::Iterator Bolletta::Iterator::operator++(int){
    Iterator aux = *this;
    if(ptr) ptr = ptr->next;
    return aux;
}

Bolletta::Iterator Bolletta::begin() const {
    Iterator aux;
    aux.ptr = first;
    return aux;
}

Bolletta::Iterator Bolletta::end() const {
    Iterator aux;
    aux.ptr = nullptr;
    return aux;
}

/*
Operator-> return a pointer to a class or object of a class,
thats why we assign it to a poiner variable
*/
Telefonata* Bolletta::Iterator::operator->() const  { return &(ptr->info); }
Telefonata& Bolletta::Iterator::operator*() const { return ptr->info; }

Telefonata& Bolletta::operator[](const Iterator& it) const {
    return it.ptr->info;
}
