#include <iostream>
#include <chrono>
#include <thread>

using namespace std;
using namespace chrono;

enum Stan {
    IDLE,
    MENU,
    STANDARD,
    BAWELNA
};

void delay(int ms) {
    this_thread::sleep_for(milliseconds(ms));
}

int main()
{
    Stan stan = IDLE;
    int wybor = 0;
    do {
        cout << "\nSTAN = " << stan << endl;
        switch (stan) {

            case IDLE:
                cout << "0 = Wlacz\n";
                cin >> wybor;

                if (wybor == 0)
                    stan = MENU;
                break;

            case MENU:
                cout << "0 = Wylacz\n";
                cout << "1 = Standard\n";
                cout << "2 = Bawelna\n";

                cin >> wybor;

                if (wybor == 0)
                    stan = IDLE;
                else if (wybor == 1)
                    stan = STANDARD;
                else if (wybor == 2)
                    stan = BAWELNA;
                else
                    cout << "Niepoprawny wybor\n";

                break;

            case STANDARD:
                cout << "Program STANDARD\n";
                delay(5000);
                cout << "Koniec STANDARD\n";
                stan = IDLE;
                break;

            case BAWELNA:
                cout << "Program BAWELNA\n";
                delay(3500);
                cout << "Koniec BAWELNA\n";
                stan = IDLE;
                break;
        }
    }
    while (true);
    return 0;
}
