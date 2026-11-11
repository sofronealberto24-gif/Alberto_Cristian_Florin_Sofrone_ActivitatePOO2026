#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Film {
private:
    char* titlu;
    char* regizor;
    float durata;


    float pretBilet;
    int nrLocuriVandute;

    static char* copiaza(const char* sursa, const char* implicit) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = implicit;
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

public:

    Film() {
        titlu = copiaza(nullptr, "Necunoscut");
        regizor = copiaza(nullptr, "Necunoscut");
        durata = 90.0f;
        pretBilet = 20.0f;
        nrLocuriVandute = 0;
    }

    Film(const char* titlu, const char* regizor, float durata, float pretBilet, int nrLocuriVandute) {
        this->titlu = copiaza(titlu, "Necunoscut");
        this->regizor = copiaza(regizor, "Necunoscut");
        this->durata = (durata > 0) ? durata : 90.0f;
        this->pretBilet = (pretBilet > 0) ? pretBilet : 20.0f;
        this->nrLocuriVandute = (nrLocuriVandute >= 0) ? nrLocuriVandute : 0;
    }

    Film(const Film& f) {
        titlu = copiaza(f.titlu, "Necunoscut");
        regizor = copiaza(f.regizor, "Necunoscut");
        durata = f.durata;
        pretBilet = f.pretBilet;
        nrLocuriVandute = f.nrLocuriVandute;
    }

    ~Film() {
        delete[] titlu;
        delete[] regizor;
    }

    Film& operator=(const Film& f) {
        if (this == &f)
            return *this;
        delete[] titlu; 
        delete[] regizor;
        titlu = copiaza(f.titlu, "Necunoscut");
        regizor = copiaza(f.regizor, "Necunoscut");
        durata = f.durata;
        pretBilet = f.pretBilet;
        nrLocuriVandute = f.nrLocuriVandute;
        return *this;
    }

    float getDurata() const { return durata; }
    void setDurata(float durataNoua) {
        if (durataNoua > 0) durata = durataNoua;
    }

    float getPretBilet() const { return pretBilet; }
    void setPretBilet(float pretNou) {
        if (pretNou > 0) pretBilet = pretNou;
    }


    int getNrLocuriVandute() const { return nrLocuriVandute; }
    void setNrLocuriVandute(int nrNou) {
        if (nrNou >= 0) nrLocuriVandute = nrNou;
    }

    const char* getTitlu() const { return titlu; }
    const char* getRegizor() const { return regizor; }

    void afisare() const {
        cout << "Film: " << titlu << " | regizor: " << regizor
            << " | durata: " << durata << " min | pret bilet: " << pretBilet
            << " lei | bilete vandute: " << nrLocuriVandute
            << " | incasari: " << pretBilet * nrLocuriVandute << " lei" << endl;
    }
};

int main() {
    cout << "--- Constructor fara parametri ---" << endl;
    Film f1;
    f1.afisare();

    cout << "\n--- Constructor cu parametri ---" << endl;
    Film f2("Inception", "Christopher Nolan", 148.0f, 35.0f, 120);
    f2.afisare();

    cout << "\n--- Validari (valori invalide) ---" << endl;
    Film f3(nullptr, "", -10, -5, -3);
    f3.afisare();

    cout << "\n--- Constructor de copiere ---" << endl;
    Film f4 = f2;
    f4.afisare();

    cout << "\n--- Accesori (get/set) ---" << endl;
    f4.setDurata(150.5f);
    f4.setPretBilet(40.0f);
    f4.setNrLocuriVandute(200);
    cout << "Durata: " << f4.getDurata() << ", pret bilet: " << f4.getPretBilet()
        << ", bilete vandute: " << f4.getNrLocuriVandute() << endl;
    f4.setDurata(-20);
    cout << "Dupa setDurata(-20): " << f4.getDurata() << endl;
    f2.afisare();

    cout << "\n--- Operator= ---" << endl;
    f1 = f2;
    f1.afisare();

    cout << "\n--- Auto-atribuire ---" << endl;
    f1 = f1;
    f1.afisare();

    cout << "\n--- Atribuire in lant ---" << endl;
    Film f5, f6;
    f5 = f6 = f4;
    f5.afisare();
    f6.afisare();

    return 0;
}