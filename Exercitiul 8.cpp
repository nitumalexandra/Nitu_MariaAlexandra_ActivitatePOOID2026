
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class SalaFitness {
private:
    const int codSala;
    string denumire;
    int nrAbonamente;
    float* preturiAbonamente;

public:
    static int nrSali;

    SalaFitness() : codSala(++nrSali) {
        denumire = "Necunoscut";
        nrAbonamente = 0;
        preturiAbonamente = nullptr;
    }

    SalaFitness(string denumire, int nrAbonamente,
        const float* preturiAbonamente)
        : codSala(++nrSali) {

        if (denumire.length() > 0) {
            this->denumire = denumire;
        }
        else {
            this->denumire = "Necunoscut";
        }

        if (nrAbonamente > 0 && preturiAbonamente != nullptr) {
            this->nrAbonamente = nrAbonamente;
            this->preturiAbonamente = new float[nrAbonamente];

            for (int i = 0; i < nrAbonamente; i++) {
                this->preturiAbonamente[i] = preturiAbonamente[i];
            }
        }
        else {
            this->nrAbonamente = 0;
            this->preturiAbonamente = nullptr;
        }
    }

    ~SalaFitness() {
        delete[] preturiAbonamente;
    }

    SalaFitness(const SalaFitness& copie)
        : codSala(++nrSali) {

        denumire = copie.denumire;
        nrAbonamente = copie.nrAbonamente;

        if (nrAbonamente > 0 &&
            copie.preturiAbonamente != nullptr) {

            preturiAbonamente = new float[nrAbonamente];

            for (int i = 0; i < nrAbonamente; i++) {
                preturiAbonamente[i] = copie.preturiAbonamente[i];
            }
        }
        else {
            nrAbonamente = 0;
            preturiAbonamente = nullptr;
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

    int getNrAbonamente() const {
        return nrAbonamente;
    }

    int getCodSala() const {
        return codSala;
    }

    const float* getPreturiAbonamente() const {
        return preturiAbonamente;
    }

    void setPreturiAbonamente(int nrAbonamente,
        const float* preturiAbonamente) {

        if (nrAbonamente > 0 && preturiAbonamente != nullptr) {

            float* copie = new float[nrAbonamente];

            for (int i = 0; i < nrAbonamente; i++) {
                copie[i] = preturiAbonamente[i];
            }

            delete[] this->preturiAbonamente;

            this->preturiAbonamente = copie;
            this->nrAbonamente = nrAbonamente;
        }
    }

    SalaFitness& operator=(const SalaFitness& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrAbonamente > 0 &&
                copie.preturiAbonamente != nullptr) {

                vectorNou = new float[copie.nrAbonamente];

                for (int i = 0; i < copie.nrAbonamente; i++) {
                    vectorNou[i] = copie.preturiAbonamente[i];
                }
            }

            try {
                this->denumire = copie.denumire;
            }
            catch (...) {
                delete[] vectorNou;
                throw;
            }

            delete[] this->preturiAbonamente;

            this->preturiAbonamente = vectorNou;

            if (vectorNou != nullptr) {
                this->nrAbonamente = copie.nrAbonamente;
            }
            else {
                this->nrAbonamente = 0;
            }
        }

        return *this;
    }

    friend ostream& operator<<(ostream& out, const SalaFitness& s) {
        out << "Cod sala: " << s.codSala << endl;
        out << "Denumire: " << s.denumire << endl;
        out << "Numar abonamente: " << s.nrAbonamente << endl;

        out << "Preturi abonamente: ";

        for (int i = 0; i < s.nrAbonamente; i++) {
            out << s.preturiAbonamente[i] << " ";
        }

        out << endl;

        return out;
    }
};

int SalaFitness::nrSali = 0;

int main() {
    float preturi[] = { 150.0f, 200.0f, 250.0f };
    SalaFitness s1;
    SalaFitness s2("World Class", 3, preturi);
    SalaFitness s3 = s2;
    s1 = s2;
    cout << "Sala 1:" << endl;
    cout << s1 << endl;

    cout << "Sala 2:" << endl;
    cout << s2 << endl;

    cout << "Sala 3:" << endl;
    cout << s3 << endl;

    cout << "Cod sala 2: " << s2.getCodSala() << endl;
    cout << "Al doilea pret: "
        << s2.getPreturiAbonamente()[1] << endl;

    return 0;
}
