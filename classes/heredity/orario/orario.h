#ifndef ORARIO_H
#define ORARIO_H
#include <iostream>

class Orario {
    friend std::ostream& operator<<(std::ostream&, const Orario&);
    private:
        int sec;
    
    public:
        explicit Orario(int o=0, int m=0, int s=0);
        int Ore() const; //{ return sec/3600; };
        int Minuti() const; // { return (sec / 60) % 60; }
        int Secondi() const; // { return sec % 60; }

        static void stampa(const Orario&);

        Orario operator+(const Orario& o) const;
        Orario operator-(const Orario& o) const;
        bool operator==(const Orario& o) const;
};

#endif