#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Calatorie {
private:
    char* numeDestinatie;
    const int idCalatorie;
    static int contorId;  

    static char* copiaza(const char* sursa) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = "Necunoscut";
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

public:
    Calatorie(const char* numeDestinatie = "Necunoscut") : idCalatorie(++contorId) {
        this->numeDestinatie = copiaza(numeDestinatie);
    }

    Calatorie(const Calatorie& c) : idCalatorie(++contorId) {
        numeDestinatie = copiaza(c.numeDestinatie);
    }

    ~Calatorie() {
        delete[] numeDestinatie;
    }

    int getIdCalatorie() const {
        return idCalatorie;
    }

    void setNumeDestinatie(const char* destinatieNoua) {
        char* nou = copiaza(destinatieNoua);
        delete[] numeDestinatie;
        numeDestinatie = nou;
    }

    const char* getNumeDestinatie() const {
        return numeDestinatie;
    }

    Calatorie& operator=(const Calatorie& c) {
        if (this != &c) {
            char* nou = copiaza(c.numeDestinatie);
            delete[] numeDestinatie;
            numeDestinatie = nou;
        }
        return *this;
    }

    void afisare() const {
        cout << "Calatorie #" << idCalatorie
            << " -> destinatie: " << numeDestinatie << endl;
    }

    Calatorie& operator()(const char* destinatieNoua) {
        setNumeDestinatie(destinatieNoua);
        return *this;
    }
};

int Calatorie::contorId = 0;

int main() {
    Calatorie c1("Paris");
    c1.afisare();

    Calatorie c2;
    c2.afisare();

    cout << "Id c1: " << c1.getIdCalatorie() << endl;

    c2.setNumeDestinatie("Roma");
    c2.afisare();

    Calatorie c3("Londra");
    c3 = c1;
    c3.afisare();

    c1("Viena");
    c1.afisare();
    c3.afisare();

    Calatorie c4 = c2;
    c4.afisare();

    return 0;
}