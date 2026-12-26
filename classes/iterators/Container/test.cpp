#include <iostream>
#include "container.h"

int sommaInteri(const Container& c){
    int s = 0;
    for(Container::Iterator it=c.begin(); it!=c.end(); ++it){
        s += c[it];
    }

    return s;
}

int main(void){
    Container c;

    c.aggiungiInTesta(5);
    c.aggiungiInTesta(7);
    c.aggiungiInTesta(8);

    int sum = sommaInteri(c);

    std::cout << sum << "\n";
}