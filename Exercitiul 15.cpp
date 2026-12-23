
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class Muzeu {
private:
    const int idMuzeu;
    char* numeMuzeu;
    int nrExponate;
    float* valoriExponate;

public:
    static int nrMuzee;

    Muzeu() : idMuzeu(++nrMuzee) {
        numeMuzeu = new char[strlen("Necunoscut") + 1];
        strcpy(numeMuzeu, "Necunoscut");

        nrExponate = 0;
        valoriExponate = nullptr;
    }

    Muzeu(const char* numeMuzeu, int nrExponate,
        const float* valoriExponate)
        : idMuzeu(++nrMuzee) {

        if (numeMuzeu != nullptr && strlen(numeMuzeu) > 0) {
            this->numeMuzeu = new char[strlen(numeMuzeu) + 1];
            strcpy(this->numeMuzeu, numeMuzeu);
        }
        else {
            this->numeMuzeu = new char[strlen("Necunoscut") + 1];
            strcpy(this->numeMuzeu, "Necunoscut");
        }

        this->nrExponate = 0;
        this->valoriExponate = nullptr;

        if (nrExponate > 0 && valoriExponate != nullptr) {
            try {
                this->valoriExponate = new float[nrExponate];

                for (int i = 0; i < nrExponate; i++) {
                    this->valoriExponate[i] = valoriExponate[i];
                }

                this->nrExponate = nrExponate;
            }
            catch (...) {
                delete[] this->numeMuzeu;
                throw;
            }
        }
    }

    Muzeu(const Muzeu& copie)
        : idMuzeu(++nrMuzee) {

        numeMuzeu = new char[strlen(copie.numeMuzeu) + 1];
        strcpy(numeMuzeu, copie.numeMuzeu);

        nrExponate = 0;
        valoriExponate = nullptr;

        if (copie.nrExponate > 0 &&
            copie.valoriExponate != nullptr) {
            try {
                valoriExponate = new float[copie.nrExponate];

                for (int i = 0; i < copie.nrExponate; i++) {
                    valoriExponate[i] = copie.valoriExponate[i];
                }

                nrExponate = copie.nrExponate;
            }
            catch (...) {
                delete[] numeMuzeu;
                throw;
            }
        }
    }

    ~Muzeu() {
        delete[] numeMuzeu;
        delete[] valoriExponate;
    }

    const char* getNumeMuzeu() const {
        return numeMuzeu;
    }

    void setNumeMuzeu(const char* numeMuzeu) {
        if (numeMuzeu != nullptr && strlen(numeMuzeu) > 0) {
            char* copie = new char[strlen(numeMuzeu) + 1];
            strcpy(copie, numeMuzeu);

            delete[] this->numeMuzeu;
            this->numeMuzeu = copie;
        }
    }

    const float* getValoriExponate() const {
        return valoriExponate;
    }

    void setValoriExponate(int nrExponate,
        const float* valoriExponate) {

        if (nrExponate > 0 && valoriExponate != nullptr) {
            float* copie = new float[nrExponate];

            for (int i = 0; i < nrExponate; i++) {
                copie[i] = valoriExponate[i];
            }

            delete[] this->valoriExponate;

            this->valoriExponate = copie;
            this->nrExponate = nrExponate;
        }
    }

    int getNrExponate() const {
        return nrExponate;
    }

    int getIdMuzeu() const {
        return idMuzeu;
    }

    Muzeu& operator=(const Muzeu& copie) {
        if (this != &copie) {

            char* numeNou = new char[strlen(copie.numeMuzeu) + 1];
            strcpy(numeNou, copie.numeMuzeu);

            float* valoriNoi = nullptr;

            try {
                if (copie.nrExponate > 0 &&
                    copie.valoriExponate != nullptr) {

                    valoriNoi = new float[copie.nrExponate];

                    for (int i = 0; i < copie.nrExponate; i++) {
                        valoriNoi[i] = copie.valoriExponate[i];
                    }
                }
            }
            catch (...) {
                delete[] numeNou;
                throw;
            }

            delete[] this->numeMuzeu;
            delete[] this->valoriExponate;

            this->numeMuzeu = numeNou;
            this->valoriExponate = valoriNoi;
            this->nrExponate =
                valoriNoi != nullptr ? copie.nrExponate : 0;
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const Muzeu& m) {

        out << "ID muzeu: " << m.idMuzeu << endl;
        out << "Nume: " << m.numeMuzeu << endl;
        out << "Numar exponate: " << m.nrExponate << endl;

        out << "Valori exponate: ";
        for (int i = 0; i < m.nrExponate; i++) {
            out << m.valoriExponate[i] << " ";
        }

        out << endl;
        return out;
    }

    bool operator!() const {
        return nrExponate == 0;
    }

    float getValoareTotala() const {
        float suma = 0;

        for (int i = 0; i < nrExponate; i++) {
            suma += valoriExponate[i];
        }

        return suma;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrExponate) {
            throw out_of_range("Index invalid!");
        }

        return valoriExponate[index];
    }
};

int Muzeu::nrMuzee = 0;

int main() {
    float valori[] = {1000.0f, 2500.0f, 4000.0f};

    Muzeu m1;
    Muzeu m2("Muzeul de Arta", 3, valori);
    Muzeu m3 = m2;

    m1 = m2;

    cout << "Muzeul 1:" << endl;
    cout << m1 << endl;

    cout << "Muzeul 2:" << endl;
    cout << m2 << endl;

    cout << "Muzeul 3:" << endl;
    cout << m3 << endl;

    if (!m1) {
        cout << "Muzeul nu are exponate." << endl;
    }
    else {
        cout << "Muzeul are exponate." << endl;
    }

    cout << "Valoarea totala: "
         << m2.getValoareTotala() << endl;

    cout << "Al doilea exponat: " << m2[1] << endl;

    m2[1] = 3000;
    cout << "Valoare modificata: " << m2[1] << endl;

    m2.setNumeMuzeu("Muzeul National");

    float valoriNoi[] = {1500.0f, 3500.0f};
    m2.setValoriExponate(2, valoriNoi);

    cout << "Dupa modificari:" << endl;
    cout << m2;

    return 0;
}
