#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Comanda {
private:
    int id;
    char* dataPlasare;
    float valoare;

    char* client;
    bool livrata;

    static char* copiaza(const char* sursa, const char* implicit) {
        if (sursa == nullptr || strlen(sursa) == 0)
            sursa = implicit;
        char* rez = new char[strlen(sursa) + 1];
        strcpy(rez, sursa);
        return rez;
    }

    static bool dataValida(const char* d) {
        if (d == nullptr || strlen(d) != 10) return false;
        if (d[2] != '.' || d[5] != '.') return false;
        for (int i = 0; i < 10; i++) {
            if (i == 2 || i == 5) continue;
            if (d[i] < '0' || d[i] > '9') return false;
        }
        int zi = (d[0] - '0') * 10 + (d[1] - '0');
        int luna = (d[3] - '0') * 10 + (d[4] - '0');
        int an = (d[6] - '0') * 1000 + (d[7] - '0') * 100 + (d[8] - '0') * 10 + (d[9] - '0');
        return zi >= 1 && zi <= 31 && luna >= 1 && luna <= 12 && an >= 2000 && an <= 2100;
    }

public:

    Comanda() {
        id = 0;
        dataPlasare = copiaza(nullptr, "01.01.2000");
        valoare = 0.0f;
        client = copiaza(nullptr, "Necunoscut");
        livrata = false;
    }

    Comanda(int id, const char* dataPlasare, float valoare, const char* client, bool livrata) {
        this->id = (id > 0) ? id : 0;
        this->dataPlasare = dataValida(dataPlasare)
            ? copiaza(dataPlasare, "01.01.2000")
            : copiaza(nullptr, "01.01.2000");
        this->valoare = (valoare >= 0) ? valoare : 0.0f;
        this->client = copiaza(client, "Necunoscut");
        this->livrata = livrata;
    }

    Comanda(const Comanda& c) {
        id = c.id;
        dataPlasare = copiaza(c.dataPlasare, "01.01.2000");
        valoare = c.valoare;
        client = copiaza(c.client, "Necunoscut");
        livrata = c.livrata;
    }

    ~Comanda() {
        delete[] dataPlasare;
        delete[] client;
    }

    Comanda& operator=(const Comanda& c) {
        if (this == &c)
            return *this;
        delete[] dataPlasare;
        delete[] client;
        id = c.id;
        dataPlasare = copiaza(c.dataPlasare, "01.01.2000");
        valoare = c.valoare;
        client = copiaza(c.client, "Necunoscut");
        livrata = c.livrata;
        return *this;
    }

    float getValoare() const { return valoare; }
    void setValoare(float valoareNoua) {
        if (valoareNoua >= 0) valoare = valoareNoua;
    }

    const char* getClient() const { return client; }
    void setClient(const char* clientNou) {
        char* nou = copiaza(clientNou, "Necunoscut");
        delete[] client;
        client = nou;
    }

    bool getLivrata() const { return livrata; }
    void setLivrata(bool l) { livrata = l; }

    int getId() const { return id; }
    const char* getDataPlasare() const { return dataPlasare; }

    void afisare() const {
        cout << "Comanda #" << id << " | data: " << dataPlasare
            << " | valoare: " << valoare << " lei | client: " << client
            << " | livrata: " << (livrata ? "da" : "nu") << endl;
    }
};

int main() {
    cout << "--- Constructor fara parametri ---" << endl;
    Comanda c1;
    c1.afisare();

    cout << "\n--- Constructor cu parametri ---" << endl;
    Comanda c2(101, "15.11.2026", 349.99f, "Ion Popescu", false);
    c2.afisare();

    cout << "\n--- Validari (valori invalide) ---" << endl;
    Comanda c3(-5, "31/12/2026", -100, "", true);
    c3.afisare();

    cout << "\n--- Constructor de copiere ---" << endl;
    Comanda c4 = c2;
    c4.afisare();

    cout << "\n--- Accesori (get/set) ---" << endl;
    c4.setValoare(500.0f);
    c4.setClient("Maria Ionescu");
    c4.setLivrata(true);
    cout << "Valoare: " << c4.getValoare() << ", client: " << c4.getClient()
        << ", livrata: " << (c4.getLivrata() ? "da" : "nu") << endl;
    c4.setValoare(-50);
    cout << "Dupa setValoare(-50): " << c4.getValoare() << endl;
    c2.afisare();

    cout << "\n--- Operator= ---" << endl;
    c1 = c2;
    c1.afisare();

    cout << "\n--- Auto-atribuire ---" << endl;
    c1 = c1;
    c1.afisare();

    cout << "\n--- Atribuire in lant ---" << endl;
    Comanda c5, c6;
    c5 = c6 = c4;
    c5.afisare();
    c6.afisare();

    return 0;
}