#ifndef CONTOBANC_H
#define CONTOBANC_H

class ContoBancario {
private:
    double saldo;

public:
    explicit ContoBancario(double saldoIniziale = 0.0);
    virtual ~ContoBancario() = default;

    virtual double preleva(double importo);
    virtual double deposita(double importo);

    double getSaldo() const;
};

class ContoCorrente : public ContoBancario {
private:
    static double spesaFissa;

public:
    explicit ContoCorrente(double saldoIniziale = 0.0);

    double preleva(double importo) override;
    double deposita(double importo) override;
};

class ContoRisparmio : public ContoBancario {
public:
    explicit ContoRisparmio(double saldoIniziale = 0.0);

    double preleva(double importo) override;
};

class ContoArancio : public ContoRisparmio {
private:
    ContoCorrente& appoggio;

public:
    ContoArancio(ContoCorrente& contoAppoggio, double saldoIniziale = 0.0);

    double preleva(double importo) override;
    double deposita(double importo) override;
};

#endif
