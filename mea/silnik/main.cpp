
int silnikPWM = 9;
int kierunek1 = 7;
int kierunek2 = 8;

void setup() {
  Serial.begin(9600);

  pinMode(silnikPWM, OUTPUT);
  pinMode(kierunek1, OUTPUT);
  pinMode(kierunek2, OUTPUT);
}

void loop() {
  int odczyt = analogRead(A0);

  // Zakres od -100 do 100
  int procent = map(odczyt, 0, 1023, -100, 100);

  // Martwa strefa na środku
  if (abs(procent) < 3) {
    procent = 0;
  }

  // Przeliczenie na PWM 0-255
  int pwm = map(abs(procent), 0, 100, 0, 255);

  if (procent < 0) {
    // Do tyłu
    digitalWrite(kierunek1, LOW);
    digitalWrite(kierunek2, HIGH);
  }
  else if (procent > 0) {
    // Do przodu
    digitalWrite(kierunek1, HIGH);
    digitalWrite(kierunek2, LOW);
  }
  else {
    // Stop
    digitalWrite(kierunek1, LOW);
    digitalWrite(kierunek2, LOW);
  }

  analogWrite(silnikPWM, pwm);

  Serial.print("Sterowanie: ");
  Serial.print(procent);
  Serial.print("% | PWM: ");
  Serial.println(pwm);

  delay(50);
}
