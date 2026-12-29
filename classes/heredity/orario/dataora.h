#ifndef DATAORA_H
#define DATAORA_H

class Dataora : public orario {
    private:
    enum days {lun, mar, mer, gio, ven, sab, dom};
    days giorno;
    int mese;
    int anno;

    public:
    int Giorno() const;
    int Mese() const;
    int Anno() const;
}

#endif