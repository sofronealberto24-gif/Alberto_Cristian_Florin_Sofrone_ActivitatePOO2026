#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Magazin {
private:
    char* nume;
    char* adresa;
    float venitAnual;

    int nrAngajati;
    float suprafata;

    static char* copiaza(const char* sursa, const char* implicit) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = implicit;
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

public:
    Magazin() {
        nume = copiaza(nullptr, "Necunoscut");
        adresa = copiaza(nullptr, "Necunoscuta");
        venitAnual = 0.0f;
        nrAngajati = 1;
        suprafata = 10.0f;
    }

    Magazin(const char* nume, const char* adresa, float venitAnual, int nrAngajati, float suprafata) {
        this->nume = copiaza(nume, "Necunoscut");
        this->adresa = copiaza(adresa, "Necunoscuta");
        this->venitAnual = (venitAnual >= 0) ? venitAnual : 0.0f;
        this->nrAngajati = (nrAngajati > 0) ? nrAngajati : 1; 
        this->suprafata = (suprafata > 0) ? suprafata : 10.0f;
    }

    Magazin(const Magazin& m) {
        nume = copiaza(m.nume, "Necunoscut");
        adresa = copiaza(m.adresa, "Necunoscuta");
        venitAnual = m.venitAnual;
        nrAngajati = m.nrAngajati;
        suprafata = m.suprafata;
    }

    ~Magazin() {
        delete[] nume;
        delete[] adresa;
    }

    Magazin& operator=(const Magazin& m) {
        if (this == &m)
            return *this;
        delete[] nume;
        delete[] adresa;
        nume = copiaza(m.nume, "Necunoscut");
        adresa = copiaza(m.adresa, "Necunoscuta");
        venitAnual = m.venitAnual;
        nrAngajati = m.nrAngajati;
        suprafata = m.suprafata;
        return *this;
    }

    float getVenitAnual() const { return venitAnual; }
    void setVenitAnual(float venitNou) {
        if (venitNou >= 0) venitAnual = venitNou;
    }

    int getNrAngajati() const { return nrAngajati; }
    void setNrAngajati(int nrNou) {
        if (nrNou > 0) nrAngajati = nrNou;
    }

    float getSuprafata() const { return suprafata; }
    void setSuprafata(float suprafataNoua) {
        if (suprafataNoua > 0) suprafata = suprafataNoua;
    }

    const char* getNume() const { return nume; }
    const char* getAdresa() const { return adresa; }

    void afisare() const {
        cout << "Magazin: " << nume << " | adresa: " << adresa
            << " | venit anual: " << venitAnual << " lei | angajati: " << nrAngajati
            << " | suprafata: " << suprafata << " mp | venit/angajat: "
            << venitAnual / nrAngajati << " lei" << endl;
    }
};

int main() {
    cout << "--- Constructor fara parametri ---" << endl;
    Magazin m1;
    m1.afisare();

    cout << "\n--- Constructor cu parametri ---" << endl;
    Magazin m2("Mega Shop", "Str. Libertatii 12, Bucuresti", 1250000.0f, 15, 320.5f);
    m2.afisare();

    cout << "\n--- Validari (valori invalide) ---" << endl;
    Magazin m3(nullptr, "", -500, 0, -20);
    m3.afisare();

    cout << "\n--- Constructor de copiere ---" << endl;
    Magazin m4 = m2;
    m4.afisare();

    cout << "\n--- Accesori (get/set) ---" << endl;
    m4.setVenitAnual(2000000.0f);
    m4.setNrAngajati(25);
    m4.setSuprafata(450.0f);
    cout << "Venit anual: " << m4.getVenitAnual() << ", angajati: " << m4.getNrAngajati()
        << ", suprafata: " << m4.getSuprafata() << endl;
    m4.setVenitAnual(-100);
    cout << "Dupa setVenitAnual(-100): " << m4.getVenitAnual() << endl;
    m2.afisare();

    cout << "\n--- Operator= ---" << endl;
    m1 = m2;
    m1.afisare();

    cout << "\n--- Auto-atribuire ---" << endl;
    m1 = m1;
    m1.afisare();

    cout << "\n--- Atribuire in lant ---" << endl;
    Magazin m5, m6;
    m5 = m6 = m4;
    m5.afisare();
    m6.afisare();

    return 0;
}