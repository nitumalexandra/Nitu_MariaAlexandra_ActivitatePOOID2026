
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class AgentieTurism {
private:
    const int codAgentie;
    string denumire;
    int nrExcursii;
    float* preturiExcursii;

public:
    static int nrAgentii;

    AgentieTurism() : codAgentie(++nrAgentii) {
        denumire = "Necunoscuta";
        nrExcursii = 0;
        preturiExcursii = nullptr;
    }

    AgentieTurism(string denumire, int nrExcursii,
        const float* preturiExcursii)
        : codAgentie(++nrAgentii) {

        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscuta";
        }

        if (nrExcursii > 0 && preturiExcursii != nullptr) {
            this->nrExcursii = nrExcursii;
            this->preturiExcursii = new float[nrExcursii];

            for (int i = 0; i < nrExcursii; i++) {
                this->preturiExcursii[i] = preturiExcursii[i];
            }
        }
        else {
            this->nrExcursii = 0;
            this->preturiExcursii = nullptr;
        }
    }

    AgentieTurism(const AgentieTurism& copie)
        : codAgentie(++nrAgentii) {

        denumire = copie.denumire;
        nrExcursii = copie.nrExcursii;

        if (nrExcursii > 0 && copie.preturiExcursii != nullptr) {
            preturiExcursii = new float[nrExcursii];

            for (int i = 0; i < nrExcursii; i++) {
                preturiExcursii[i] = copie.preturiExcursii[i];
            }
        }
        else {
            nrExcursii = 0;
            preturiExcursii = nullptr;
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

    int getNrExcursii() const {
        return nrExcursii;
    }

    int getCodAgentie() const {
        return codAgentie;
    }

    const float* getPreturiExcursii() const {
        return preturiExcursii;
    }

    void setPreturiExcursii(int nrExcursii,
        const float* preturiExcursii) {

        if (nrExcursii > 0 && preturiExcursii != nullptr) {
            float* copie = new float[nrExcursii];

            for (int i = 0; i < nrExcursii; i++) {
                copie[i] = preturiExcursii[i];
            }

            delete[] this->preturiExcursii;

            this->preturiExcursii = copie;
            this->nrExcursii = nrExcursii;
        }
    }

    AgentieTurism& operator=(const AgentieTurism& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrExcursii > 0 &&
                copie.preturiExcursii != nullptr) {

                vectorNou = new float[copie.nrExcursii];

                for (int i = 0; i < copie.nrExcursii; i++) {
                    vectorNou[i] = copie.preturiExcursii[i];
                }
            }

            try {
                this->denumire = copie.denumire;
            }
            catch (...) {
                delete[] vectorNou;
                throw;
            }

            delete[] this->preturiExcursii;

            this->preturiExcursii = vectorNou;

            if (vectorNou != nullptr) {
                this->nrExcursii = copie.nrExcursii;
            }
            else {
                this->nrExcursii = 0;
            }
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const AgentieTurism& a) {

        out << "Cod agentie: " << a.codAgentie << endl;
        out << "Denumire: " << a.denumire << endl;
        out << "Numar excursii: " << a.nrExcursii << endl;

        out << "Preturi excursii: ";
        for (int i = 0; i < a.nrExcursii; i++) {
            out << a.preturiExcursii[i] << " ";
        }

        out << endl;
        return out;
    }

    ~AgentieTurism() {
        delete[] preturiExcursii;
    }
};

int AgentieTurism::nrAgentii = 0;

int main() {
    float preturi[] = { 500.0f, 750.5f, 1200.0f };

    AgentieTurism a1;
    AgentieTurism a2("TravelGo", 3, preturi);
    AgentieTurism a3 = a2;


    cout << "Agentia 1:" << endl;
    cout << a1 << endl;
    cout << "Agentia 2:" << endl;
    cout << a2 << endl;

    cout << "Agentia 3:" << endl;
    cout << a3 << endl;

    cout << "Al doilea pret din agentia 2: "
        << a2.getPreturiExcursii()[1] << endl;

    return 0;
}
