#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Produs {
private:
    char* nume;
    float pret;
    char* categorie;


    int stoc;
    float tva;

    static char* copiaza(const char* sursa, const char* implicit) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = implicit;
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

public:
    Produs() {
        nume = copiaza(nullptr, "Necunoscut");
        pret = 1.0f;
        categorie = copiaza(nullptr, "Necategorizat");
        stoc = 0;
        tva = 19.0f;
    }

    Produs(const char* nume, float pret, const char* categorie, int stoc, float tva) {
        this->nume = copiaza(nume, "Necunoscut");
        this->pret = (pret > 0) ? pret : 1.0f;
        this->categorie = copiaza(categorie, "Necategorizat");
        this->stoc = (stoc >= 0) ? stoc : 0;
        this->tva = (tva >= 0 && tva <= 100) ? tva : 19.0f;
    }

    Produs(const Produs& p) {
        nume = copiaza(p.nume, "Necunoscut");
        pret = p.pret;
        categorie = copiaza(p.categorie, "Necategorizat");
        stoc = p.stoc;
        tva = p.tva;
    }

    ~Produs() {
        delete[] nume;
        delete[] categorie;
    }


    Produs& operator=(const Produs& p) {
        if (this == &p)
            return *this;
        delete[] nume;
        delete[] categorie;
        nume = copiaza(p.nume, "Necunoscut");
        categorie = copiaza(p.categorie, "Necategorizat");
        pret = p.pret;
        stoc = p.stoc;
        tva = p.tva;
        return *this;
    }

    float getPret() const { return pret; }
    void setPret(float pretNou) {
        if (pretNou > 0) pret = pretNou;
    }

    int getStoc() const { return stoc; }
    void setStoc(int stocNou) {
        if (stocNou >= 0) stoc = stocNou;
    }

    float getTva() const { return tva; }
    void setTva(float tvaNou) {
        if (tvaNou >= 0 && tvaNou <= 100) tva = tvaNou;
    }

    const char* getNume() const { return nume; }
    const char* getCategorie() const { return categorie; }

    void afisare() const {
        cout << "Produs: " << nume << " | categorie: " << categorie
            << " | pret: " << pret << " lei | stoc: " << stoc
            << " | TVA: " << tva << "% | pret final: "
            << pret * (1 + tva / 100) << " lei" << endl;
    }
};

int main() {
    cout << "--- Constructor fara parametri ---" << endl;
    Produs p1;
    p1.afisare();

    cout << "\n--- Constructor cu parametri ---" << endl;
    Produs p2("Laptop", 3500.5f, "Electronice", 10, 19);
    p2.afisare();

    cout << "\n--- Validari (valori invalide) ---" << endl;
    Produs p3(nullptr, -5, "", -3, 250);
    p3.afisare();

    cout << "\n--- Constructor de copiere ---" << endl;
    Produs p4 = p2;
    p4.afisare();

    cout << "\n--- Accesori (get/set) ---" << endl;
    p4.setPret(2999.99f);
    p4.setStoc(25);
    p4.setTva(9);
    cout << "Pret: " << p4.getPret() << ", stoc: " << p4.getStoc()
        << ", TVA: " << p4.getTva() << endl;
    p4.setPret(-10);
    cout << "Dupa setPret(-10): " << p4.getPret() << endl;
    p2.afisare();

    cout << "\n--- Operator= ---" << endl;
    p1 = p2;
    p1.afisare();

    cout << "\n--- Auto-atribuire ---" << endl;
    p1 = p1;
    p1.afisare();

    cout << "\n--- Atribuire in lant ---" << endl;
    Produs p5, p6;
    p5 = p6 = p4;
    p5.afisare();
    p6.afisare();

    return 0;
}