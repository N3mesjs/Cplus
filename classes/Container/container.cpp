#include "container.h"

Container::Node::Node(int x, Node* n)
    : info(x), next(first) {}

Container::aggiungiInTesta(int x){
    first = new Node(x, first);
}

Container::Iterator& Container::Iterator::operator==(const Iterator& i){
    return ptr == i.ptr;
}

Container::Iterator& Container::Iterator::operator!=(const Iterator& i){
    return ptr != i.ptr;
}

Container::Iterator& Container::Iterator::operator++(){
    if(ptr) {
        ptr = ptr->next; 
        return *this;
    }
}