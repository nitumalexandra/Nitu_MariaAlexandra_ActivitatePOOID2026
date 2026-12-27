
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <cstring>
#include <exception>
#include <stdexcept>
using namespace std;

class ServiceAuto {
private:
    const int CODUnic;
    string adresa;
    int nrReparatii;
    float* costuriReparatii;

public:
    static int nrServiceuri;

    ServiceAuto() : CODUnic(++nrServiceuri) {
        adresa = " ";
        nrReparatii = 0;
        costuriReparatii = nullptr;
    }

    ServiceAuto(string adresa, int nrReparatii,
        const float* costuriReparatii)
        : CODUnic(++nrServiceuri) {

        if (adresa.length() > 0) {
            this->adresa = adresa;
        }
        else {
            this->adresa = "Necunoscuta";
        }

        if (nrReparatii > 0 && costuriReparatii != nullptr) {
            this->nrReparatii = nrReparatii;
            this->costuriReparatii = new float[nrReparatii];

            for (int i = 0; i < nrReparatii; i++) {
                this->costuriReparatii[i] = costuriReparatii[i];
            }
        }
        else {
            this->nrReparatii = 0;
            this->costuriReparatii = nullptr;
        }
    }

    ServiceAuto(const ServiceAuto& copie)
        : CODUnic(++nrServiceuri) {

        this->adresa = copie.adresa;
        this->nrReparatii = copie.nrReparatii;

        if (copie.nrReparatii > 0 &&
            copie.costuriReparatii != nullptr) {

            this->costuriReparatii =
                new float[this->nrReparatii];

            for (int i = 0; i < this->nrReparatii; i++) {
                this->costuriReparatii[i] =
                    copie.costuriReparatii[i];
            }
        }
        else {
            this->nrReparatii = 0;
            this->costuriReparatii = nullptr;
        }
    }

    ~ServiceAuto() {
        if (this->costuriReparatii != nullptr) {
            delete[] this->costuriReparatii;
        }
    }

    int getCODUnic() const {
        return this->CODUnic;
    }

    string getAdresa() const {
        return this->adresa;
    }

    int getNrReparatii() const {
        return this->nrReparatii;
    }

    const float* getCosturiReparatii() const {
        return this->costuriReparatii;
    }

    void setAdresa(string adresaNoua) {
        if (adresaNoua.length() > 0) {
            this->adresa = adresaNoua;
        }
        else {
            throw exception();
        }
    }

    void setCosturiReparatii(int nrReparatii,
        const float* costuriReparatii) {

        if (nrReparatii > 0 && costuriReparatii != nullptr) {
            float* copie = new float[nrReparatii];

            for (int i = 0; i < nrReparatii; i++) {
                copie[i] = costuriReparatii[i];
            }

            delete[] this->costuriReparatii;

            this->costuriReparatii = copie;
            this->nrReparatii = nrReparatii;
        }
        else {
            delete[] this->costuriReparatii;
            this->costuriReparatii = nullptr;
            this->nrReparatii = 0;
        }
    }

    ServiceAuto& operator=(const ServiceAuto& copie) {
        if (this != &copie) {
            float* vectorNou = nullptr;

            if (copie.nrReparatii > 0 &&
                copie.costuriReparatii != nullptr) {

                vectorNou = new float[copie.nrReparatii];

                for (int i = 0; i < copie.nrReparatii; i++) {
                    vectorNou[i] = copie.costuriReparatii[i];
                }
            }

            try {
                this->adresa = copie.adresa;
            }
            catch (...) {
                delete[] vectorNou;
                throw;
            }

            if (this->costuriReparatii != nullptr) {
                delete[] this->costuriReparatii;
                this->costuriReparatii = nullptr;
            }

            this->costuriReparatii = vectorNou;
            this->nrReparatii = copie.nrReparatii;
        }

        return *this;
    }

    void afisareService() const {
        cout << "Codul unic este: " << CODUnic << endl;
        cout << "Adresa este: " << adresa << endl;
        cout << "Numarul de reparatii este: "
            << nrReparatii << endl;

        cout << "Costurile reparatiilor sunt: ";
        for (int i = 0; i < nrReparatii; i++) {
            cout << costuriReparatii[i] << " ";
        }
        cout << endl;
    }

    friend ostream& operator<<(ostream& out,
        const ServiceAuto& s) {

        out << "Codul unic este: " << s.CODUnic << endl;
        out << "Adresa este: " << s.adresa << endl;
        out << "Numarul de reparatii este: "
            << s.nrReparatii << endl;

        out << "Costurile reparatiilor sunt: ";
        for (int i = 0; i < s.nrReparatii; i++) {
            out << s.costuriReparatii[i] << " ";
        }

        out << endl;
        return out;
    }

    friend istream& operator>>(istream& in, ServiceAuto& s) {
        string adresaNoua;
        int nrNou;

        cout << "Introduceti adresa: ";
        getline(in >> ws, adresaNoua);

        cout << "Introduceti numarul de reparatii: ";
        in >> nrNou;

        if (!in) {
            return in;
        }

        if (nrNou < 0) {
            throw invalid_argument("Numar invalid!");
        }

        float* vectorNou = nullptr;

        if (nrNou > 0) {
            vectorNou = new float[nrNou];

            try {
                for (int i = 0; i < nrNou; i++) {
                    cout << "Cost reparatie " << i + 1 << ": ";
                    in >> vectorNou[i];

                    if (!in) {
                        delete[] vectorNou;
                        return in;
                    }
                }
            }
            catch (...) {
                delete[] vectorNou;
                throw;
            }
        }

        try {
            s.adresa = adresaNoua;
        }
        catch (...) {
            delete[] vectorNou;
            throw;
        }

        delete[] s.costuriReparatii;
        s.costuriReparatii = vectorNou;
        s.nrReparatii = nrNou;

        return in;
    }

    bool operator!() const {
        return nrReparatii == 0;
    }

    float& operator[](int index) {
        if (index < 0 || index >= nrReparatii) {
            throw out_of_range("Index invalid!");
        }

        return costuriReparatii[index];
    }

    bool operator<(const ServiceAuto& s) const {
        return this->nrReparatii < s.nrReparatii;
    }

    ServiceAuto operator+(float costNou) const {
        if (costNou < 0) {
            throw invalid_argument("Cost invalid!");
        }

        ServiceAuto rezultat(*this);

        float* vectorNou = new float[rezultat.nrReparatii + 1];

        for (int i = 0; i < rezultat.nrReparatii; i++) {
            vectorNou[i] = rezultat.costuriReparatii[i];
        }

        vectorNou[rezultat.nrReparatii] = costNou;

        delete[] rezultat.costuriReparatii;

        rezultat.costuriReparatii = vectorNou;
        rezultat.nrReparatii++;

        return rezultat;
    }

    ServiceAuto& operator++() {
        for (int i = 0; i < nrReparatii; i++) {
            costuriReparatii[i]++;
        }

        return *this;
    }

    float getCostTotal() const {
        float suma = 0;

        for (int i = 0; i < nrReparatii; i++) {
            suma += costuriReparatii[i];
        }

        return suma;
    }
};

int ServiceAuto::nrServiceuri = 0;

int main() {
    float costuri[] = { 150.0f, 300.0f, 450.0f };

    ServiceAuto s1;
    ServiceAuto s2("Bucuresti", 3, costuri);

    ServiceAuto s3 = s2;

    s1 = s2;

    cout << "Service 1:" << endl;
    s1.afisareService();

    cout << endl << "Service 2:" << endl;
    cout << s2;

    cout << endl << "Service 3:" << endl;
    cout << s3;

    if (!s1) {
        cout << "Service-ul nu are reparatii." << endl;
    }
    else {
        cout << "Service-ul are reparatii." << endl;
    }

    cout << "Primul cost: " << s2[0] << endl;

    s2[0] = 200;
    cout << "Primul cost modificat: " << s2[0] << endl;

    if (s1 < s2) {
        cout << "Service 1 are mai putine reparatii." << endl;
    }
    else {
        cout << "Service 1 nu are mai putine reparatii." << endl;
    }

    ServiceAuto s4 = s2 + 500;
    cout << endl << "Dupa adaugarea unei reparatii:" << endl;
    cout << s4;

    ++s2;
    cout << endl << "Dupa incrementarea costurilor:" << endl;
    cout << s2;

    cout << "Costul total: " << s2.getCostTotal() << endl;

    ServiceAuto s5;
    cout << endl << "Introduceti date pentru service 5:" << endl;
    cin >> s5;

    cout << endl << "Service 5:" << endl;
    cout << s5;

    cout << "Numarul de service-uri create: "
        << ServiceAuto::nrServiceuri << endl;

    return 0;
}
