
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

class Uczen {
private:
    string imie, nazwisko, klasa;
    int numer;

public:
    Uczen(string i = "", string n = "", string k = "", int nr = 0) {
        imie = i;
        nazwisko = n;
        klasa = k;
        numer = nr;
    }

    void wypisz() const {
        cout << imie << " " << nazwisko << " "
             << klasa << " " << numer << endl;
    }

    void zapisz(ofstream& plik) const {
        plik << imie << " " << nazwisko << " "
             << klasa << " " << numer << endl;
    }

    string pobierzNazwisko() const {
        return nazwisko;
    }

    string pobierzKlase() const {
        return klasa;
    }
};

class Grupa {
private:
    string nazwa;
    vector<Uczen> uczniowie;

public:
    Grupa(string n) {
        nazwa = n;
    }

    string pobierzNazwe() const {
        return nazwa;
    }

    void dodajUcznia(Uczen u) {
        uczniowie.push_back(u);
    }

    void wypisz() const {
        cout << "\nKlasa: " << nazwa << endl;

        int i = 0;
        while (i < uczniowie.size()) {
            uczniowie[i].wypisz();
            i++;
        }
    }

    void zapiszDoPliku(ofstream& plik) const {
        int i = 0;
        while (i < uczniowie.size()) {
            uczniowie[i].zapisz(plik);
            i++;
        }
    }

    void sortujUczniow() {
        for (int i = 0; i < uczniowie.size(); i++) {
            for (int j = 0; j < uczniowie.size() - 1; j++) {
                if (uczniowie[j].pobierzNazwisko() >
                    uczniowie[j + 1].pobierzNazwisko()) {

                    swap(uczniowie[j], uczniowie[j + 1]);
                }
            }
        }
    }
};

class Szkola {
private:
    vector<Grupa> grupy;

public:
    void wczytaj(ifstream& plik) {
        string imie, nazwisko, klasa;
        int numer;

        while (plik >> imie >> nazwisko >> klasa >> numer) {
            Uczen u(imie, nazwisko, klasa, numer);

            int i = 0;

            while (i < grupy.size() &&
                   grupy[i].pobierzNazwe() != klasa) {
                i++;
            }

            if (i < grupy.size()) {
                grupy[i].dodajUcznia(u);
            } else {
                Grupa g(klasa);
                g.dodajUcznia(u);
                grupy.push_back(g);
            }
        }
    }

    void sortuj() {
        int i = 0;

        while (i < grupy.size()) {
            grupy[i].sortujUczniow();
            i++;
        }

        for (int i = 0; i < grupy.size(); i++) {
            for (int j = 0; j < grupy.size() - 1; j++) {
                if (stoi(grupy[j].pobierzNazwe()) >
                    stoi(grupy[j + 1].pobierzNazwe())) {

                    swap(grupy[j], grupy[j + 1]);
                }
            }
        }
    }

    void wypisz() const {
        int i = 0;

        while (i < grupy.size()) {
            grupy[i].wypisz();
            i++;
        }
    }

    void zapiszDoPliku() const {
        ofstream plik("wynik.txt");

        if (!plik) {
            cout << "Blad otwarcia pliku!" << endl;
            return;
        }

        int i = 0;

        while (i < grupy.size()) {
            grupy[i].zapiszDoPliku(plik);
            i++;
        }

        plik.close();
    }
};

int main() {
    ifstream plik("a.txt");

    if (!plik) {
        cout << "Nie mozna otworzyc pliku!" << endl;
        return 1;
    }

    Szkola szkola;

    szkola.wczytaj(plik);
    plik.close();

    szkola.sortuj();
    szkola.wypisz();
    szkola.zapiszDoPliku();

    return 0;
}
