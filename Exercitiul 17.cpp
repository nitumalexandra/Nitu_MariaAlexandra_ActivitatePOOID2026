
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class Spital {
private:
    const int CODUnic;
    string denumire;
    int nrSectii;
    float* bugeteSectii;

public:
    static int nrSpitale;

    Spital() : CODUnic(++nrSpitale) {
        denumire = "Necunoscut";
        nrSectii = 0;
        bugeteSectii = nullptr;
    }

    Spital(string denumire, int nrSectii, const float* bugeteSectii)
        : CODUnic(++nrSpitale) {

        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscut";
        }

        if (nrSectii > 0 && bugeteSectii != nullptr) {
            this->nrSectii = nrSectii;
            this->bugeteSectii = new float[nrSectii];

            for (int i = 0; i < nrSectii; i++) {
                this->bugeteSectii[i] = bugeteSectii[i];
            }
        }
        else {
            this->nrSectii = 0;
            this->bugeteSectii = nullptr;
        }
    }

    Spital(const Spital& copie) : CODUnic(++nrSpitale) {
        this->denumire = copie.denumire;
        this->nrSectii = copie.nrSectii;

        if (copie.nrSectii > 0 && copie.bugeteSectii != nullptr) {
            this->bugeteSectii = new float[this->nrSectii];

            for (int i = 0; i < this->nrSectii; i++) {
                this->bugeteSectii[i] = copie.bugeteSectii[i];
            }
        }
        else {
            this->nrSectii = 0;
            this->bugeteSectii = nullptr;
        }
    }

    ~Spital() {
        delete[] bugeteSectii;
    }

    int getCODUnic() const {
        return CODUnic;
    }

    string getDenumire() const {
        return denumire;
    }

    int getNrSectii() const {
        return nrSectii;
    }

    const float* getBugeteSectii() const {
        return bugeteSectii;
    }

    void setDenumire(string denumire) {
        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
    }

    void setBugeteSectii(int nrSectii, const float* bugeteSectii) {
        if (nrSectii > 0 && bugeteSectii != nullptr) {
            float* copie = new float[nrSectii];

            for (int i = 0; i < nrSectii; i++) {
                copie[i] = bugeteSectii[i];
            }

            delete[] this->bugeteSectii;

            this->bugeteSectii = copie;
            this->nrSectii = nrSectii;
        }
        else {
            delete[] this->bugeteSectii;
            this->bugeteSectii = nullptr;
            this->nrSectii = 0;
        }
    }

    Spital& operator=(const Spital& copie) {
        if (this != &copie) {
            float* vectorNou = nullptr;

            if (copie.nrSectii > 0 && copie.bugeteSectii != nullptr) {
                vectorNou = new float[copie.nrSectii];

                for (int i = 0; i < copie.nrSectii; i++) {
                    vectorNou[i] = copie.bugeteSectii[i];
                }
            }

            delete[] this->bugeteSectii;

            this->bugeteSectii = vectorNou;
            this->nrSectii = copie.nrSectii;
            this->denumire = copie.denumire;
        }

        return *this;
    }

    void afisareSpital() const {
        cout << "Cod unic: " << CODUnic << endl;
        cout << "Denumire: " << denumire << endl;
        cout << "Numar sectii: " << nrSectii << endl;

        cout << "Bugete sectii: ";
        for (int i = 0; i < nrSectii; i++) {
            cout << bugeteSectii[i] << " ";
        }
        cout << endl;
    }

    friend ostream& operator<<(ostream& out, const Spital& s) {
        out << "Cod unic: " << s.CODUnic << endl;
        out << "Denumire: " << s.denumire << endl;
        out << "Numar sectii: " << s.nrSectii << endl;

        out << "Bugete sectii: ";
        for (int i = 0; i < s.nrSectii; i++) {
            out << s.bugeteSectii[i] << " ";
        }

        out << endl;
        return out;
    }

    friend istream& operator>>(istream& in, Spital& s) {
        string denumireNoua;
        int nrNou = 0;

        cout << "Introduceti denumirea: ";
        getline(in >> ws, denumireNoua);

        cout << "Introduceti numarul de sectii: ";
        if (!(in >> nrNou)) {
            return in;
        }

        if (nrNou < 0) {
            in.setstate(ios::failbit);
            return in;
        }

        float* vectorNou = nullptr;

        if (nrNou > 0) {
            vectorNou = new float[nrNou];

            for (int i = 0; i < nrNou; i++) {
                cout << "Buget sectie " << i + 1 << ": ";

                if (!(in >> vectorNou[i])) {
                    delete[] vectorNou;
                    return in;
                }
            }
        }

        s.denumire = denumireNoua;

        delete[] s.bugeteSectii;
        s.bugeteSectii = vectorNou;
        s.nrSectii = nrNou;

        return in;
    }

    bool operator!() const {
        return nrSectii == 0;
    }

    float& operator[](int index) {
        if (index >= 0 && index < nrSectii) {
            return bugeteSectii[index];
        }

        static float valoareInvalida = 0;
        return valoareInvalida;
    }

    bool operator<(const Spital& s) const {
        return this->nrSectii < s.nrSectii;
    }

    Spital operator+(float bugetNou) const {
        Spital rezultat(*this);

        if (bugetNou >= 0) {
            float* vectorNou = new float[rezultat.nrSectii + 1];

            for (int i = 0; i < rezultat.nrSectii; i++) {
                vectorNou[i] = rezultat.bugeteSectii[i];
            }

            vectorNou[rezultat.nrSectii] = bugetNou;

            delete[] rezultat.bugeteSectii;

            rezultat.bugeteSectii = vectorNou;
            rezultat.nrSectii++;
        }

        return rezultat;
    }

    Spital& operator++() {
        for (int i = 0; i < nrSectii; i++) {
            bugeteSectii[i]++;
        }

        return *this;
    }

    float getBugetTotal() const {
        float suma = 0;

        for (int i = 0; i < nrSectii; i++) {
            suma += bugeteSectii[i];
        }

        return suma;
    }
};

int Spital::nrSpitale = 0;

int main() {
    float bugete[] = { 1000.0f, 2000.0f, 3000.0f };

    Spital s1;
    Spital s2("Spital Central", 3, bugete);
    Spital s3 = s2;

    s1 = s2;

    cout << "Spital 1:" << endl;
    s1.afisareSpital();

    cout << endl << "Spital 2:" << endl;
    cout << s2;

    cout << endl << "Spital 3:" << endl;
    cout << s3;

    if (!s1) {
        cout << "Spitalul nu are sectii." << endl;
    }
    else {
        cout << "Spitalul are sectii." << endl;
    }

    cout << "Primul buget: " << s2[0] << endl;

    s2[0] = 1500;
    cout << "Buget modificat: " << s2[0] << endl;

    if (s1 < s2) {
        cout << "Spitalul 1 are mai putine sectii." << endl;
    }
    else {
        cout << "Spitalul 1 nu are mai putine sectii." << endl;
    }

    Spital s4 = s2 + 4000;

    cout << endl << "Dupa adaugarea unei sectii:" << endl;
    cout << s4;

    ++s2;

    cout << endl << "Dupa incrementarea bugetelor:" << endl;
    cout << s2;

    cout << "Buget total: " << s2.getBugetTotal() << endl;

    Spital s5;

    cout << endl << "Introduceti date pentru spitalul 5:" << endl;
    if (cin >> s5) {
        cout << endl << "Spitalul 5:" << endl;
        cout << s5;
    }
    else {
        cout << "Date invalide" << endl;
    }

    cout << "Numar spitale create: "
        << Spital::nrSpitale << endl;

    return 0;
}
