
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class SalonInfrumusetare {
private:
    const int idSalon;
    char* numeSalon;
    int nrServicii;
    float* preturiServicii;

public:
    static int nrSaloane;

    SalonInfrumusetare() : idSalon(++nrSaloane) {
        numeSalon = new char[strlen("Necunoscut") + 1];
        strcpy(numeSalon, "Necunoscut");

        nrServicii = 0;
        preturiServicii = nullptr;
    }

    SalonInfrumusetare(const char* numeSalon, int nrServicii,
        const float* preturiServicii)
        : idSalon(++nrSaloane) {

        if (numeSalon != nullptr && strlen(numeSalon) > 0) {
            this->numeSalon = new char[strlen(numeSalon) + 1];
            strcpy(this->numeSalon, numeSalon);
        }
        else {
            this->numeSalon = new char[strlen("Necunoscut") + 1];
            strcpy(this->numeSalon, "Necunoscut");
        }

        this->nrServicii = 0;
        this->preturiServicii = nullptr;

        if (nrServicii > 0 && preturiServicii != nullptr) {
            try {
                this->preturiServicii = new float[nrServicii];

                for (int i = 0; i < nrServicii; i++) {
                    this->preturiServicii[i] = preturiServicii[i];
                }

                this->nrServicii = nrServicii;
            }
            catch (...) {
                delete[] this->numeSalon;
                throw;
            }
        }
    }

    SalonInfrumusetare(const SalonInfrumusetare& copie)
        : idSalon(++nrSaloane) {

        numeSalon = new char[strlen(copie.numeSalon) + 1];
        strcpy(numeSalon, copie.numeSalon);

        nrServicii = 0;
        preturiServicii = nullptr;

        if (copie.nrServicii > 0 &&
            copie.preturiServicii != nullptr) {
            try {
                preturiServicii = new float[copie.nrServicii];

                for (int i = 0; i < copie.nrServicii; i++) {
                    preturiServicii[i] = copie.preturiServicii[i];
                }

                nrServicii = copie.nrServicii;
            }
            catch (...) {
                delete[] numeSalon;
                throw;
            }
        }
    }

    ~SalonInfrumusetare() {
        delete[] numeSalon;
        delete[] preturiServicii;
    }

    const char* getNumeSalon() const {
        return numeSalon;
    }

    void setNumeSalon(const char* numeSalon) {
        if (numeSalon != nullptr && strlen(numeSalon) > 0) {
            char* copie = new char[strlen(numeSalon) + 1];
            strcpy(copie, numeSalon);

            delete[] this->numeSalon;
            this->numeSalon = copie;
        }
    }

    const float* getPreturiServicii() const {
        return preturiServicii;
    }

    void setPreturiServicii(int nrServicii,
        const float* preturiServicii) {

        if (nrServicii > 0 && preturiServicii != nullptr) {
            float* copie = new float[nrServicii];

            for (int i = 0; i < nrServicii; i++) {
                copie[i] = preturiServicii[i];
            }

            delete[] this->preturiServicii;

            this->preturiServicii = copie;
            this->nrServicii = nrServicii;
        }
    }

    int getNrServicii() const {
        return nrServicii;
    }

    int getIdSalon() const {
        return idSalon;
    }

    SalonInfrumusetare& operator=(const SalonInfrumusetare& copie) {
        if (this != &copie) {

            char* numeNou = new char[strlen(copie.numeSalon) + 1];
            strcpy(numeNou, copie.numeSalon);

            float* preturiNoi = nullptr;

            try {
                if (copie.nrServicii > 0 &&
                    copie.preturiServicii != nullptr) {

                    preturiNoi = new float[copie.nrServicii];

                    for (int i = 0; i < copie.nrServicii; i++) {
                        preturiNoi[i] = copie.preturiServicii[i];
                    }
                }
            }
            catch (...) {
                delete[] numeNou;
                throw;
            }

            delete[] this->numeSalon;
            delete[] this->preturiServicii;

            this->numeSalon = numeNou;
            this->preturiServicii = preturiNoi;
            this->nrServicii =
                preturiNoi != nullptr ? copie.nrServicii : 0;
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const SalonInfrumusetare& s) {

        out << "ID salon: " << s.idSalon << endl;
        out << "Nume: " << s.numeSalon << endl;
        out << "Numar servicii: " << s.nrServicii << endl;

        out << "Preturi servicii: ";
        for (int i = 0; i < s.nrServicii; i++) {
            out << s.preturiServicii[i] << " ";
        }

        out << endl;
        return out;
    }

    bool operator!() const {
        return nrServicii == 0;
    }

    float getPretMinim() const {
        if (nrServicii == 0) {
            return 0;
        }

        float minim = preturiServicii[0];

        for (int i = 1; i < nrServicii; i++) {
            if (preturiServicii[i] < minim) {
                minim = preturiServicii[i];
            }
        }

        return minim;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrServicii) {
            throw out_of_range("Index invalid");
        }

        return preturiServicii[index];
    }
};

int SalonInfrumusetare::nrSaloane = 0;

int main() {
    float preturi[] = { 100.0f, 150.0f, 250.0f };

    SalonInfrumusetare s1;
    SalonInfrumusetare s2("Beauty Studio", 3, preturi);
    SalonInfrumusetare s3 = s2;

    s1 = s2;

    cout << "Salon 1:" << endl;
    cout << s1 << endl;

    cout << "Salon 2:" << endl;
    cout << s2 << endl;

    cout << "Salon 3:" << endl;
    cout << s3 << endl;

    if (!s1) {
        cout << "Salonul nu are servicii." << endl;
    }
    else {
        cout << "Salonul are servicii." << endl;
    }

    cout << "Pretul minim: " << s2.getPretMinim() << endl;

    cout << "Al doilea pret: " << s2[1] << endl;

    s2[1] = 175;
    cout << "Pret modificat: " << s2[1] << endl;

    s2.setNumeSalon("Elegance Beauty");

    float preturiNoi[] = { 120.0f, 180.0f };
    s2.setPreturiServicii(2, preturiNoi);

    cout << "Dupa modificari:" << endl;
    cout << s2;

    return 0;
}
