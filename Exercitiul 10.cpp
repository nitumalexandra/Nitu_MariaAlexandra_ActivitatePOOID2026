
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class ClinicaVeterinara {
private:
    const int codClinica;
    string denumire;
    int nrServicii;
    float* preturiServicii;

public:
    static int nrClinici;
    ClinicaVeterinara() : codClinica(++nrClinici) {
        denumire = "Necunoscuta";
        nrServicii = 0;
        preturiServicii = nullptr;
    }

    ClinicaVeterinara(string denumire, int nrServicii,
        const float* preturiServicii)
        : codClinica(++nrClinici) {

        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscuta";
        }

        if (nrServicii > 0 && preturiServicii != nullptr) {
            this->nrServicii = nrServicii;
            this->preturiServicii = new float[nrServicii];

            for (int i = 0; i < nrServicii; i++) {
                this->preturiServicii[i] = preturiServicii[i];
            }
        }
        else {
            this->nrServicii = 0;
            this->preturiServicii = nullptr;
        }
    }

    ClinicaVeterinara(const ClinicaVeterinara& copie)
        : codClinica(++nrClinici) {

        denumire = copie.denumire;
        nrServicii = copie.nrServicii;

        if (nrServicii > 0 && copie.preturiServicii != nullptr) {
            preturiServicii = new float[nrServicii];

            for (int i = 0; i < nrServicii; i++) {
                preturiServicii[i] = copie.preturiServicii[i];
            }
        }
        else {
            nrServicii = 0;
            preturiServicii = nullptr;
        }
    }

    string getDenumire() const {
        return denumire;
    }
    void setDenumire(string denumire) {
        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
    }
    int getNrServicii() const {
        return nrServicii;
    }
    int getCodClinica() const {
        return codClinica;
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

    //operatorul =
    ClinicaVeterinara& operator=(const ClinicaVeterinara& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrServicii > 0 &&
                copie.preturiServicii != nullptr) {

                vectorNou = new float[copie.nrServicii];

                for (int i = 0; i < copie.nrServicii; i++) {
                    vectorNou[i] = copie.preturiServicii[i];
                }
            }

            try {
                this->denumire = copie.denumire;
            }
            catch (...) {
                delete[] vectorNou;
                throw;
            }

            delete[] this->preturiServicii;

            this->preturiServicii = vectorNou;
            this->nrServicii =
                vectorNou != nullptr ? copie.nrServicii : 0;
        }

        return *this;
    }

    //operatorul<<
    friend ostream& operator<<(ostream& out,
        const ClinicaVeterinara& c) {

        out << "Cod clinica: " << c.codClinica << endl;
        out << "Denumire: " << c.denumire << endl;
        out << "Numar servicii: " << c.nrServicii << endl;

        out << "Preturi servicii: ";
        for (int i = 0; i < c.nrServicii; i++) {
            out << c.preturiServicii[i] << " ";
        }

        out << endl;
        return out;
    }

    ~ClinicaVeterinara() {
        delete[] preturiServicii;
    }
};

int ClinicaVeterinara::nrClinici = 0;

int main() {
    float preturi[] = { 50.0f, 100.0f, 150.0f };
    ClinicaVeterinara c1;
    ClinicaVeterinara c2("VetA", 3, preturi);
    ClinicaVeterinara c3 = c2;
    c1 = c2;

    cout << "Clinica 1:" << endl;
    cout << c1 << endl;
    cout << "Clinica 2:" << endl;
    cout << c2 << endl;
    cout << "Clinica 3:" << endl;
    cout << c3 << endl;

    return 0;
}
