
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class ParcDistractii {
private:
    const int idParc;
    char* numeParc;
    int nrAtractii;
    float* preturiAtractii;

public:
    static int nrParcuri;

    ParcDistractii() : idParc(++nrParcuri) {
        numeParc = new char[strlen("Necunoscut") + 1];
        strcpy(numeParc, "Necunoscut");

        nrAtractii = 0;
        preturiAtractii = nullptr;
    }

    ParcDistractii(const char* numeParc, int nrAtractii,
        const float* preturiAtractii)
        : idParc(++nrParcuri) {

        if (numeParc != nullptr && strlen(numeParc) > 0) {
            this->numeParc = new char[strlen(numeParc) + 1];
            strcpy(this->numeParc, numeParc);
        }
        else {
            this->numeParc = new char[strlen("Necunoscut") + 1];
            strcpy(this->numeParc, "Necunoscut");
        }

        this->nrAtractii = 0;
        this->preturiAtractii = nullptr;

        if (nrAtractii > 0 && preturiAtractii != nullptr) {
            try {
                this->preturiAtractii = new float[nrAtractii];

                for (int i = 0; i < nrAtractii; i++) {
                    this->preturiAtractii[i] = preturiAtractii[i];
                }

                this->nrAtractii = nrAtractii;
            }
            catch (...) {
                delete[] this->numeParc;
                throw;
            }
        }
    }

    ParcDistractii(const ParcDistractii& copie)
        : idParc(++nrParcuri) {

        numeParc = new char[strlen(copie.numeParc) + 1];
        strcpy(numeParc, copie.numeParc);

        nrAtractii = 0;
        preturiAtractii = nullptr;

        if (copie.nrAtractii > 0 &&
            copie.preturiAtractii != nullptr) {
            try {
                preturiAtractii = new float[copie.nrAtractii];

                for (int i = 0; i < copie.nrAtractii; i++) {
                    preturiAtractii[i] = copie.preturiAtractii[i];
                }

                nrAtractii = copie.nrAtractii;
            }
            catch (...) {
                delete[] numeParc;
                throw;
            }
        }
    }

    ~ParcDistractii() {
        delete[] numeParc;
        delete[] preturiAtractii;
    }

    const char* getNumeParc() const {
        return numeParc;
    }

    void setNumeParc(const char* numeParc) {
        if (numeParc != nullptr && strlen(numeParc) > 0) {
            char* copie = new char[strlen(numeParc) + 1];
            strcpy(copie, numeParc);

            delete[] this->numeParc;
            this->numeParc = copie;
        }
    }

    const float* getPreturiAtractii() const {
        return preturiAtractii;
    }

    void setPreturiAtractii(int nrAtractii,
        const float* preturiAtractii) {

        if (nrAtractii > 0 && preturiAtractii != nullptr) {
            float* copie = new float[nrAtractii];

            for (int i = 0; i < nrAtractii; i++) {
                copie[i] = preturiAtractii[i];
            }

            delete[] this->preturiAtractii;

            this->preturiAtractii = copie;
            this->nrAtractii = nrAtractii;
        }
    }

    int getNrAtractii() const {
        return nrAtractii;
    }

    int getIdParc() const {
        return idParc;
    }

    ParcDistractii& operator=(const ParcDistractii& copie) {
        if (this != &copie) {

            char* numeNou = new char[strlen(copie.numeParc) + 1];
            strcpy(numeNou, copie.numeParc);

            float* preturiNoi = nullptr;

            try {
                if (copie.nrAtractii > 0 &&
                    copie.preturiAtractii != nullptr) {

                    preturiNoi = new float[copie.nrAtractii];

                    for (int i = 0; i < copie.nrAtractii; i++) {
                        preturiNoi[i] = copie.preturiAtractii[i];
                    }
                }
            }
            catch (...) {
                delete[] numeNou;
                throw;
            }

            delete[] this->numeParc;
            delete[] this->preturiAtractii;

            this->numeParc = numeNou;
            this->preturiAtractii = preturiNoi;
            this->nrAtractii =
                preturiNoi != nullptr ? copie.nrAtractii : 0;
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const ParcDistractii& p) {

        out << "ID parc: " << p.idParc << endl;
        out << "Nume: " << p.numeParc << endl;
        out << "Numar atractii: " << p.nrAtractii << endl;

        out << "Preturi atractii: ";
        for (int i = 0; i < p.nrAtractii; i++) {
            out << p.preturiAtractii[i] << " ";
        }

        out << endl;
        return out;
    }

    bool operator!() const {
        return nrAtractii == 0;
    }

    float getPretMediu() const {
        if (nrAtractii == 0) {
            return 0;
        }

        float suma = 0;

        for (int i = 0; i < nrAtractii; i++) {
            suma += preturiAtractii[i];
        }

        return suma / nrAtractii;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrAtractii) {
            throw out_of_range("Index invalid!");
        }

        return preturiAtractii[index];
    }
};

int ParcDistractii::nrParcuri = 0;

int main() {
    float preturi[] = { 25.0f, 40.0f, 60.0f };

    ParcDistractii p1;
    ParcDistractii p2("Adventure Park", 3, preturi);
    ParcDistractii p3 = p2;

    p1 = p2;

    cout << "Parcul 1:" << endl;
    cout << p1 << endl;

    cout << "Parcul 2:" << endl;
    cout << p2 << endl;

    cout << "Parcul 3:" << endl;
    cout << p3 << endl;

    if (!p1) {
        cout << "Parcul nu are atractii." << endl;
    }
    else {
        cout << "Parcul are atractii." << endl;
    }

    cout << "Pretul mediu: " << p2.getPretMediu() << endl;

    cout << "Al doilea pret: " << p2[1] << endl;

    p2[1] = 45;
    cout << "Pret modificat: " << p2[1] << endl;

    p2.setNumeParc("Fun Park");

    float preturiNoi[] = { 30.0f, 50.0f };
    p2.setPreturiAtractii(2, preturiNoi);

    cout << "Dupa modificari:" << endl;
    cout << p2;

    return 0;
}
