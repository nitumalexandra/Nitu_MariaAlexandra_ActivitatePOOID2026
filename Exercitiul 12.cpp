
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;

class Hotel {
private:
    const int idHotel;
    char* numeHotel;
    int nrCamere;
    float* preturiCamere;

public:
    static int nrHoteluri;

    Hotel() : idHotel(++nrHoteluri) {
        numeHotel = new char[strlen("Necunoscut") + 1];
        strcpy(numeHotel, "Necunoscut");

        nrCamere = 0;
        preturiCamere = nullptr;
    }

    Hotel(const char* numeHotel, int nrCamere,
        const float* preturiCamere)
        : idHotel(++nrHoteluri) {

        if (numeHotel != nullptr && strlen(numeHotel) > 0) {
            this->numeHotel = new char[strlen(numeHotel) + 1];
            strcpy(this->numeHotel, numeHotel);
        }
        else {
            this->numeHotel = new char[strlen("Necunoscut") + 1];
            strcpy(this->numeHotel, "Necunoscut");
        }

        this->nrCamere = 0;
        this->preturiCamere = nullptr;

        if (nrCamere > 0 && preturiCamere != nullptr) {
            try {
                this->preturiCamere = new float[nrCamere];

                for (int i = 0; i < nrCamere; i++) {
                    this->preturiCamere[i] = preturiCamere[i];
                }

                this->nrCamere = nrCamere;
            }
            catch (...) {
                delete[] this->numeHotel;
                throw;
            }
        }
    }

    Hotel(const Hotel& copie)
        : idHotel(++nrHoteluri) {

        numeHotel = new char[strlen(copie.numeHotel) + 1];
        strcpy(numeHotel, copie.numeHotel);

        nrCamere = 0;
        preturiCamere = nullptr;

        if (copie.nrCamere > 0 &&
            copie.preturiCamere != nullptr) {
            try {
                preturiCamere = new float[copie.nrCamere];

                for (int i = 0; i < copie.nrCamere; i++) {
                    preturiCamere[i] = copie.preturiCamere[i];
                }

                nrCamere = copie.nrCamere;
            }
            catch (...) {
                delete[] numeHotel;
                throw;
            }
        }
    }

    ~Hotel() {
        delete[] numeHotel;
        delete[] preturiCamere;
    }

    const char* getNumeHotel() const {
        return numeHotel;
    }

    void setNumeHotel(const char* numeHotel) {
        if (numeHotel != nullptr && strlen(numeHotel) > 0) {
            char* copie = new char[strlen(numeHotel) + 1];
            strcpy(copie, numeHotel);

            delete[] this->numeHotel;
            this->numeHotel = copie;
        }
    }

    const float* getPreturiCamere() const {
        return preturiCamere;
    }

    void setPreturiCamere(int nrCamere,
        const float* preturiCamere) {

        if (nrCamere > 0 && preturiCamere != nullptr) {
            float* copie = new float[nrCamere];

            for (int i = 0; i < nrCamere; i++) {
                copie[i] = preturiCamere[i];
            }

            delete[] this->preturiCamere;

            this->preturiCamere = copie;
            this->nrCamere = nrCamere;
        }
    }

    int getNrCamere() const {
        return nrCamere;
    }

    int getIdHotel() const {
        return idHotel;
    }

    Hotel& operator=(const Hotel& copie) {
        if (this != &copie) {

            char* numeNou = new char[strlen(copie.numeHotel) + 1];
            strcpy(numeNou, copie.numeHotel);

            float* preturiNoi = nullptr;

            try {
                if (copie.nrCamere > 0 &&
                    copie.preturiCamere != nullptr) {

                    preturiNoi = new float[copie.nrCamere];

                    for (int i = 0; i < copie.nrCamere; i++) {
                        preturiNoi[i] = copie.preturiCamere[i];
                    }
                }
            }
            catch (...) {
                delete[] numeNou;
                throw;
            }

            delete[] this->numeHotel;
            delete[] this->preturiCamere;

            this->numeHotel = numeNou;
            this->preturiCamere = preturiNoi;
            this->nrCamere =
                preturiNoi != nullptr ? copie.nrCamere : 0;
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const Hotel& h) {
        out << "ID hotel: " << h.idHotel << endl;
        out << "Nume: " << h.numeHotel << endl;
        out << "Numar camere: " << h.nrCamere << endl;

        out << "Preturi camere: ";
        for (int i = 0; i < h.nrCamere; i++) {
            out << h.preturiCamere[i] << " ";
        }

        out << endl;
        return out;
    }

    bool operator!() const {
        return nrCamere == 0;
    }

    float getPretMaxim() const {
        if (nrCamere == 0) {
            return 0;
        }

        float maxim = preturiCamere[0];

        for (int i = 1; i < nrCamere; i++) {
            if (preturiCamere[i] > maxim) {
                maxim = preturiCamere[i];
            }
        }

        return maxim;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrCamere) {
            throw out_of_range("Index invalid!");
        }

        return preturiCamere[index];
    }
};

int Hotel::nrHoteluri = 0;

int main() {
    float preturi[] = { 200.0f, 350.0f, 500.0f };

    Hotel h1;
    Hotel h2("Grand Hotel", 3, preturi);
    Hotel h3 = h2;

    h1 = h2;

    cout << "Hotel 1:" << endl;
    cout << h1 << endl;
    cout << "Hotel 2:" << endl;
    cout << h2 << endl;
    cout << "Hotel 3:" << endl;
    cout << h3 << endl;

    if (!h1) {
        cout << "Hotelul nu are camere." << endl;
    }
    else {
        cout << "Hotelul are camere." << endl;
    }
    cout << "Pret maxim: " << h2.getPretMaxim() << endl;
    cout << "Primul pret: " << h2[0] << endl;
    h2[0] = 250;
    cout << "Primul pret modificat: " << h2[0] << endl;

    return 0;
}
