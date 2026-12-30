#include "contobancario.h"

ContoBancario::ContoBancario(double saldoIniziale)
    : saldo(saldoIniziale > 0.0 ? saldoIniziale : 0.0) {}

double ContoBancario::preleva(double importo) {
    if (importo > 0.0) {
        saldo -= importo;
    }
    return saldo;
}

double ContoBancario::deposita(double importo) {
    if (importo > 0.0) {
        saldo += importo;
    }
    return saldo;
}

double ContoBancario::getSaldo() const {
    return saldo;
}

// Ogni ContoCorrente condivide la stessa spesa fissa.
double ContoCorrente::spesaFissa = 1.0;

ContoCorrente::ContoCorrente(double saldoIniziale)
    : ContoBancario(saldoIniziale) {}

double ContoCorrente::preleva(double importo) {
    if (importo > 0.0) {
        ContoBancario::preleva(importo + spesaFissa);
    }
    return getSaldo();
}

double ContoCorrente::deposita(double importo) {
    if (importo > 0.0) {
        ContoBancario::deposita(importo);
        ContoBancario::preleva(spesaFissa);
    }
    return getSaldo();
}

ContoRisparmio::ContoRisparmio(double saldoIniziale)
    : ContoBancario(saldoIniziale) {}

double ContoRisparmio::preleva(double importo) {
    if (importo > 0.0 && importo <= getSaldo()) {
        return ContoBancario::preleva(importo);
    }
    return getSaldo();
}

ContoArancio::ContoArancio(ContoCorrente& contoAppoggio, double saldoIniziale)
    : ContoRisparmio(saldoIniziale), appoggio(contoAppoggio) {}

double ContoArancio::preleva(double importo) {
    if (importo > 0.0 && importo <= getSaldo()) {
        ContoRisparmio::preleva(importo);
        appoggio.deposita(importo);
    }
    return getSaldo();
}

double ContoArancio::deposita(double importo) {
    if (importo > 0.0) {
        appoggio.preleva(importo);
        ContoRisparmio::deposita(importo);
    }
    return getSaldo();
}
