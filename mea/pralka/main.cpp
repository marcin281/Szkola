
#include <Adafruit_LiquidCrystal.h>
#include <Keypad.h>

Adafruit_LiquidCrystal lcd_1(0);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys),
                       rowPins, colPins, ROWS, COLS);

// PIN SILNIKA
const int silnik = 10;

enum Stan {
  STAN_WYLACZONY,
  STAN_MENU,
  STAN_STANDARD,
  STAN_BAWELNA
};

Stan stan = STAN_WYLACZONY;

unsigned long czasStart = 0;

void pokazStan()
{
  lcd_1.clear();

  switch (stan)
  {
    case STAN_WYLACZONY:
      lcd_1.print("Wylaczone");
      lcd_1.setCursor(0, 1);
      lcd_1.print("0 = Wlacz");
      break;

    case STAN_MENU:
      lcd_1.print("Wybierz program");
      lcd_1.setCursor(0, 1);
      lcd_1.print("1=Std 2=Bawelna");
      break;

    case STAN_STANDARD:
      lcd_1.print("Program");
      lcd_1.setCursor(0, 1);
      lcd_1.print("STANDARD");
      break;

    case STAN_BAWELNA:
      lcd_1.print("Program");
      lcd_1.setCursor(0, 1);
      lcd_1.print("BAWELNA");
      break;
  }
}

void setup()
{
  lcd_1.begin(16, 2);
  lcd_1.setBacklight(1);

  pinMode(silnik, OUTPUT);
  digitalWrite(silnik, LOW);

  pokazStan();
}

void loop()
{
  char klawisz = keypad.getKey();

  switch (stan)
  {
    case STAN_WYLACZONY:

      if (klawisz == '0')
      {
        stan = STAN_MENU;
        pokazStan();
      }

      break;

    case STAN_MENU:

      if (klawisz == '0' || klawisz == '*')
      {
        stan = STAN_WYLACZONY;
        pokazStan();
      }

      else if (klawisz == '1')
      {
        stan = STAN_STANDARD;
        czasStart = millis();

        digitalWrite(silnik, HIGH);

        pokazStan();
      }

      else if (klawisz == '2')
      {
        stan = STAN_BAWELNA;
        czasStart = millis();

        digitalWrite(silnik, HIGH);

        pokazStan();
      }

      break;

    case STAN_STANDARD:

      if (millis() - czasStart >= 5000)
      {
        digitalWrite(silnik, LOW);

        lcd_1.clear();
        lcd_1.print("Koniec STANDARD");

        delay(1500);

        stan = STAN_WYLACZONY;
        pokazStan();
      }

      break;

    case STAN_BAWELNA:

      if (millis() - czasStart >= 3500)
      {
        digitalWrite(silnik, LOW);

        lcd_1.clear();
        lcd_1.print("Koniec BAWELNA");

        delay(1500);

        stan = STAN_WYLACZONY;
        pokazStan();
      }

      break;
  }
}
