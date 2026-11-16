#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Animal {
private:
    char* nume;
    int varsta;
    float greutate;


    char* specie;
    bool vaccinat;

    static char* copiaza(const char* sursa, const char* implicit) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = implicit;
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

public:
    Animal() {
        nume = copiaza(nullptr, "Necunoscut");
        varsta = 0;
        greutate = 1.0f;
        specie = copiaza(nullptr, "Necunoscuta");
        vaccinat = false;
    }

    Animal(const char* nume, int varsta, float greutate, const char* specie, bool vaccinat) {
        this->nume = copiaza(nume, "Necunoscut");
        this->varsta = (varsta >= 0 && varsta <= 100) ? varsta : 0;
        this->greutate = (greutate > 0) ? greutate : 1.0f;
        this->specie = copiaza(specie, "Necunoscuta");
        this->vaccinat = vaccinat;
    }

    Animal(const Animal& a) {
        nume = copiaza(a.nume, "Necunoscut");
        varsta = a.varsta;
        greutate = a.greutate;
        specie = copiaza(a.specie, "Necunoscuta");
        vaccinat = a.vaccinat;
    }

    ~Animal() {
        delete[] nume;
        delete[] specie;
    }

    Animal& operator=(const Animal& a) {
        if (this == &a)
            return *this;
        delete[] nume;
        delete[] specie;
        nume = copiaza(a.nume, "Necunoscut");
        specie = copiaza(a.specie, "Necunoscuta");
        varsta = a.varsta;
        greutate = a.greutate;
        vaccinat = a.vaccinat;
        return *this;
    }

    float getGreutate() const { return greutate; }
    void setGreutate(float greutateNoua) {
        if (greutateNoua > 0) greutate = greutateNoua;
    }

    const char* getSpecie() const { return specie; }
    void setSpecie(const char* specieNoua) {
        char* nou = copiaza(specieNoua, "Necunoscuta");
        delete[] specie;
        specie = nou;
    }

    bool getVaccinat() const { return vaccinat; }
    void setVaccinat(bool v) { vaccinat = v; }

    const char* getNume() const { return nume; }
    int getVarsta() const { return varsta; }

    void afisare() const {
        cout << "Animal: " << nume << " | specie: " << specie
            << " | varsta: " << varsta << " ani | greutate: " << greutate
            << " kg | vaccinat: " << (vaccinat ? "da" : "nu") << endl;
    }
};

int main() {
    cout << "--- Constructor fara parametri ---" << endl;
    Animal a1;
    a1.afisare();

    cout << "\n--- Constructor cu parametri ---" << endl;
    Animal a2("Rex", 5, 28.5f, "Caine", true);
    a2.afisare();

    cout << "\n--- Validari (valori invalide) ---" << endl;
    Animal a3(nullptr, -4, -10, "", false);
    a3.afisare();

    cout << "\n--- Constructor de copiere ---" << endl;
    Animal a4 = a2;
    a4.afisare();

    cout << "\n--- Accesori (get/set) ---" << endl;
    a4.setGreutate(30.2f);
    a4.setSpecie("Lup");
    a4.setVaccinat(false);
    cout << "Greutate: " << a4.getGreutate() << ", specie: " << a4.getSpecie()
        << ", vaccinat: " << (a4.getVaccinat() ? "da" : "nu") << endl;
    a4.setGreutate(-7);
    cout << "Dupa setGreutate(-7): " << a4.getGreutate() << endl;
    a2.afisare();

    cout << "\n--- Operator= ---" << endl;
    a1 = a2;
    a1.afisare();

    cout << "\n--- Auto-atribuire ---" << endl;
    a1 = a1;
    a1.afisare();

    cout << "\n--- Atribuire in lant ---" << endl;
    Animal a5, a6;
    a5 = a6 = a4;
    a5.afisare();
    a6.afisare();

    return 0;
}