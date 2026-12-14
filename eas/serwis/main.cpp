
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;

class ZlecenieSerwisowe {
private:
    string numerZlecenia;
    string klient;
    string modelSprzetu;
    bool czyFirma;
    int priorytet;
    double kosztBazowy;

public:
    ZlecenieSerwisowe(string n, string k, string m, bool f, int p, double koszt) {
        numerZlecenia = n;
        klient = k;
        modelSprzetu = m;
        czyFirma = f;
        priorytet = p;
        kosztBazowy = koszt;
    }

    double obliczKosztKoncowy() const {
        double koszt = kosztBazowy;

        if (priorytet == 2)
            koszt = koszt * 1.2;

        if (priorytet == 3)
            koszt = koszt * 1.5;

        if (czyFirma == true)
            koszt = koszt * 0.9;

        return koszt;
    }

    void wyswietlInformacje() const {
        cout << fixed << setprecision(2);
        cout << "\nNumer: " << numerZlecenia << endl;
        cout << "Klient: " << klient << endl;
        cout << "Sprzet: " << modelSprzetu << endl;
        cout << "Koszt bazowy: " << kosztBazowy << " zl" << endl;
        cout << "Koszt koncowy: " << obliczKosztKoncowy() << " zl" << endl;
    }

    string pobierzLinieDoRaportu() const {
        string tekst = numerZlecenia + " | " + klient + " | " +
                       modelSprzetu + " | " +
                       to_string(obliczKosztKoncowy()) + " zl";

        return tekst;
    }
};


class MenadzerSerwisu {
private:
    vector<ZlecenieSerwisowe> listaZlecen;
    int licznikZlecen = 1;

public:

    void dodajZlecenie() {
        string klient, model;
        int firma, priorytet, wybor;
        double koszt = 0;

        cin.ignore();

        cout << "Podaj klienta: ";
        getline(cin, klient);

        cout << "Podaj model sprzetu: ";
        getline(cin, model);

        do {
            cout << "Czy firma? (1-Tak, 0-Nie): ";
            cin >> firma;
        } while (firma != 0 && firma != 1);

        do {
            cout << "Priorytet (1-Standard, 2-Pilny, 3-Ekspres): ";
            cin >> priorytet;
        } while (priorytet < 1 || priorytet > 3);

        cout << "\nUSLUGI:\n";
        cout << "1. Czyszczenie - 80 zl\n";
        cout << "2. Instalacja systemu - 120 zl\n";
        cout << "3. Odzyskiwanie danych - 200 zl\n";
        cout << "4. Diagnostyka - 50 zl\n";
        cout << "0. Koniec\n";

        int ile = 0;

        do {
            cout << "Wybor: ";
            cin >> wybor;

            if (wybor == 1) {
                koszt += 80;
                ile++;
            }
            else if (wybor == 2) {
                koszt += 120;
                ile++;
            }
            else if (wybor == 3) {
                koszt += 200;
                ile++;
            }
            else if (wybor == 4) {
                koszt += 50;
                ile++;
            }
            else if (wybor != 0) {
                cout << "Niepoprawny wybor!\n";
            }

        } while (wybor != 0 || ile == 0);

        string numer = "ZLEC/2026/00" + to_string(licznikZlecen);

        ZlecenieSerwisowe z(numer, klient, model, firma, priorytet, koszt);

        listaZlecen.push_back(z);
        licznikZlecen++;

        cout << "Dodano zlecenie! Koszt: "
             << fixed << setprecision(2)
             << z.obliczKosztKoncowy() << " zl\n";
    }

    void wyswietlWszystkie() const {
        if (listaZlecen.empty()) {
            cout << "Brak zlecen!\n";
        }

        for (int i = 0; i < listaZlecen.size(); i++) {
            listaZlecen[i].wyswietlInformacje();
        }
    }

    bool zapiszRaportDoPliku() const {
        ofstream plik("raport_konsola.txt");

        if (!plik.is_open())
            return false;

        for (int i = 0; i < listaZlecen.size(); i++) {
            plik << listaZlecen[i].pobierzLinieDoRaportu() << endl;
        }

        plik.close();
        return true;
    }
};


int main() {
    MenadzerSerwisu serwis;
    int wybor;

    do {
        cout << "\n=== SYSTEM SERWISU IT ===\n";
        cout << "1. Dodaj zlecenie\n";
        cout << "2. Wyswietl zlecenia\n";
        cout << "3. Zapisz raport\n";
        cout << "0. Wyjscie\n";
        cout << "Wybor: ";

        cin >> wybor;

        switch (wybor) {
            case 1:
                serwis.dodajZlecenie();
                break;

            case 2:
                serwis.wyswietlWszystkie();
                break;

            case 3:
                if (serwis.zapiszRaportDoPliku())
                    cout << "Zapisano raport!\n";
                else
                    cout << "Blad zapisu!\n";
                break;

            case 0:
                cout << "Koniec programu!\n";
                break;

            default:
                cout << "Niepoprawny wybor!\n";
        }

    } while (wybor != 0);

    return 0;
}
