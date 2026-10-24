#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <cstring>

using namespace std;

class Masina {
private:
    char* marca;
    int anFabricatie;
    float putereMotor;


    float consum;
    int nrUsi;

public:

    Masina() {
        marca = new char[strlen("Necunoscut") + 1];
        strcpy(marca, "Necunoscut");

        anFabricatie = 2000;
        putereMotor = 75;
        consum = 7.0;
        nrUsi = 4;
    }

    Masina(const char* marca, int anFabricatie, float putereMotor,
        float consum, int nrUsi)
    {
        if (marca == nullptr || strlen(marca) == 0) {
            this->marca = new char[strlen("Necunoscut") + 1];
            strcpy(this->marca, "Necunoscut");
        }
        else {
            this->marca = new char[strlen(marca) + 1];
            strcpy(this->marca, marca);
        }

        this->anFabricatie = (anFabricatie > 1885) ? anFabricatie : 2000;
        this->putereMotor = (putereMotor > 0) ? putereMotor : 75;
        this->consum = (consum > 0) ? consum : 7;
        this->nrUsi = (nrUsi > 0) ? nrUsi : 4;
    }

    Masina(const Masina& m) {
        marca = new char[strlen(m.marca) + 1];
        strcpy(marca, m.marca);

        anFabricatie = m.anFabricatie;
        putereMotor = m.putereMotor;
        consum = m.consum;
        nrUsi = m.nrUsi;
    }

    Masina& operator=(const Masina& m) {
        if (this != &m) {
            delete[] marca;

            marca = new char[strlen(m.marca) + 1];
            strcpy(marca, m.marca);

            anFabricatie = m.anFabricatie;
            putereMotor = m.putereMotor;
            consum = m.consum;
            nrUsi = m.nrUsi;
        }
        return *this;
    }

    ~Masina() {
        delete[] marca;
    }

    float getConsum() const { return consum; }
    void setConsum(float c) { if (c > 0) consum = c; }

    int getNrUsi() const { return nrUsi; }
    void setNrUsi(int n) { if (n > 0) nrUsi = n; }

    float getPutereMotor() const { return putereMotor; }
    void setPutereMotor(float p) { if (p > 0) putereMotor = p; }

    void afisare() const {
        cout << "Marca: " << marca
            << ", An: " << anFabricatie
            << ", Putere: " << putereMotor << " CP"
            << ", Consum: " << consum << " l/100km"
            << ", Nr usi: " << nrUsi << endl;
    }
};


int main() {
    cout << "Test constructor fara parametri:\n";
    Masina m1;
    m1.afisare();

    cout << "\nTest constructor cu parametri:\n";
    Masina m2("Dacia", 2018, 110, 6.2, 5);
    m2.afisare();

    cout << "\nTest constructor de copiere:\n";
    Masina m3 = m2;
    m3.afisare();

    cout << "\nTest operator = :\n";
    m1 = m3;
    m1.afisare();

    cout << "\nTest set/get:\n";
    m1.setConsum(5.5);
    m1.setNrUsi(3);
    m1.setPutereMotor(95);
    cout << "Consum nou: " << m1.getConsum() << endl;
    cout << "Nr usi: " << m1.getNrUsi() << endl;
    cout << "Putere: " << m1.getPutereMotor() << endl;

    return 0;
}