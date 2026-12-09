
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class Librarie {
private:
    const int idLibrarie;
    char* nume;
    int nrCarti;
    float* preturiCarti;

public:
    static int nrLibrarii;
    Librarie() : idLibrarie(++nrLibrarii) {
        nume = new char[strlen("Necunoscut") + 1];
        strcpy(nume, "Necunoscut");

        nrCarti = 0;
        preturiCarti = nullptr;
    }

    Librarie(const char* nume, int nrCarti,
        const float* preturiCarti)
        : idLibrarie(++nrLibrarii) {

        if (nume != nullptr && strlen(nume) > 0) {
            this->nume = new char[strlen(nume) + 1];
            strcpy(this->nume, nume);
        }
        else {
            this->nume = new char[strlen("Necunoscut") + 1];
            strcpy(this->nume, "Necunoscut");
        }

        this->nrCarti = 0;
        this->preturiCarti = nullptr;

        if (nrCarti > 0 && preturiCarti != nullptr) {
            try {
                this->preturiCarti = new float[nrCarti];

                for (int i = 0; i < nrCarti; i++) {
                    this->preturiCarti[i] = preturiCarti[i];
                }

                this->nrCarti = nrCarti;
            }
            catch (...) {
                delete[] this->nume;
                throw;
            }
        }
    }

    Librarie(const Librarie& copie)
        : idLibrarie(++nrLibrarii) {

        nume = new char[strlen(copie.nume) + 1];
        strcpy(nume, copie.nume);

        nrCarti = 0;
        preturiCarti = nullptr;

        if (copie.nrCarti > 0 && copie.preturiCarti != nullptr) {
            try {
                preturiCarti = new float[copie.nrCarti];

                for (int i = 0; i < copie.nrCarti; i++) {
                    preturiCarti[i] = copie.preturiCarti[i];
                }

                nrCarti = copie.nrCarti;
            }
            catch (...) {
                delete[] nume;
                throw;
            }
        }
    }

    ~Librarie() {
        delete[] nume;
        delete[] preturiCarti;
    }

    const char* getNume() const {
        return nume;
    }

    void setNume(const char* nume) {
        if (nume != nullptr && strlen(nume) > 0) {
            char* copie = new char[strlen(nume) + 1];
            strcpy(copie, nume);

            delete[] this->nume;
            this->nume = copie;
        }
    }

    const float* getPreturiCarti() const {
        return preturiCarti;
    }

    void setPreturiCarti(int nrCarti, const float* preturiCarti) {
        if (nrCarti > 0 && preturiCarti != nullptr) {
            float* copie = new float[nrCarti];

            for (int i = 0; i < nrCarti; i++) {
                copie[i] = preturiCarti[i];
            }

            delete[] this->preturiCarti;

            this->preturiCarti = copie;
            this->nrCarti = nrCarti;
        }
    }

    int getNrCarti() const {
        return nrCarti;
    }

    int getIdLibrarie() const {
        return idLibrarie;
    }

    Librarie& operator=(const Librarie& copie) {
        if (this != &copie) {

            char* numeNou = new char[strlen(copie.nume) + 1];
            strcpy(numeNou, copie.nume);

            float* preturiNoi = nullptr;

            try {
                if (copie.nrCarti > 0 &&
                    copie.preturiCarti != nullptr) {

                    preturiNoi = new float[copie.nrCarti];

                    for (int i = 0; i < copie.nrCarti; i++) {
                        preturiNoi[i] = copie.preturiCarti[i];
                    }
                }
            }
            catch (...) {
                delete[] numeNou;
                throw;
            }

            delete[] this->nume;
            delete[] this->preturiCarti;

            this->nume = numeNou;
            this->preturiCarti = preturiNoi;

            if (preturiNoi != nullptr) {
                this->nrCarti = copie.nrCarti;
            }
            else {
                this->nrCarti = 0;
            }
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const Librarie& l) {
        out << "ID librarie: " << l.idLibrarie << endl;
        out << "Nume: " << l.nume << endl;
        out << "Numar carti: " << l.nrCarti << endl;

        out << "Preturi carti: ";
        for (int i = 0; i < l.nrCarti; i++) {
            out << l.preturiCarti[i] << " ";
        }

        out << endl;
        return out;
    }

    bool operator!() const {
        return nrCarti == 0;
    }

    float getPretMediu() const {
        if (nrCarti == 0) {
            return 0;
        }

        float suma = 0;

        for (int i = 0; i < nrCarti; i++) {
            suma += preturiCarti[i];
        }

        return suma / nrCarti;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrCarti) {
            throw out_of_range("Index invalid!");
        }

        return preturiCarti[index];
    }
};

int Librarie::nrLibrarii = 0;

int main() {
    float preturi[] = { 30.0f, 45.5f, 60.0f };

    Librarie l1;
    Librarie l2("Carturesti", 3, preturi);
    Librarie l3 = l2;

    l1 = l2;

    cout << "Libraria 1:" << endl;
    cout << l1 << endl;
    cout << "Libraria 2:" << endl;
    cout << l2 << endl;

    cout << "Libraria 3:" << endl;
    cout << l3 << endl;

    // operatorul!
    if (!l2) {
        cout << "Libraria nu are carti." << endl;
    }
    else {
        cout << "Libraria are carti." << endl;
    }

    cout << "Pretul mediu: " << l2.getPretMediu() << endl;
    cout << "Al doilea pret: " << l2[1] << endl;
    l2[1] = 50;
    cout << "Al doilea pret modificat: " << l2[1] << endl;
    l2.setNume("Libraria Centrala");
    cout << "Nume modificat: " << l2.getNume() << endl;
    float preturiNoi[] = { 20, 35 };
    l2.setPreturiCarti(2, preturiNoi);
    cout << "Dupa modificarea preturilor:" << endl;
    cout << l2;

    return 0;
}
