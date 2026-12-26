#include "container.h"

Container::Container() : first(nullptr) {}

Container::Node::Node(int x, Node* n)
    : info(x), next(n) {}

void Container::aggiungiInTesta(int x){
    first = new Node(x, first);
}

bool Container::Iterator::operator==(const Iterator& i){
    return ptr == i.ptr;
}

bool Container::Iterator::operator!=(const Iterator& i){
    return ptr != i.ptr;
}

Container::Iterator& Container::Iterator::operator++(){
    //if(ptr) {
        ptr = ptr->next; 
        return *this;
    //}
}

Container::Iterator Container::begin() const {
    Iterator aux;
    aux.ptr = first;
    return aux;
}

Container::Iterator Container::end() const {
    Iterator aux;
    aux.ptr = nullptr;
    return aux;
}

int& Container::operator[](const Container::Iterator& it) const {
    return it.ptr->info;
}