#include <iostream>
#include "orario.h"

Orario::Orario(int o, int m, int s) {
    if(o < 0 || o > 23 || m<0 || m>59 || s<0 || s>59){
        sec = 0;
    } else {
        sec = o*3600 + m*60 + s;
    }
}

int Orario::Ore() const{
    return sec/3600;
}

int Orario::Minuti() const{
    return (sec / 60) % 60;
}

int Orario::Secondi() const{
    return sec % 60;
}

Orario Orario::operator+(const Orario& o) const {
    Orario aux;
    aux.sec = (sec + o.sec) % 86400;
    return aux;
}

Orario Orario::operator-(const Orario& o) const{
    Orario aux;
    aux.sec = (sec - o.sec) % 86400;
    if(aux.sec < 0) {
        aux.sec = 0;
    } 
    return aux;
}

bool Orario::operator==(const Orario& o) const{
    return sec == o.sec;
}

std::ostream& operator<<(std::ostream& out, const Orario& o){
    return out << Ore() << ":" << Minuti() << ":" << Secondi();
}