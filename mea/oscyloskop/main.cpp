const int panelPin = A0;
const int motorPin = 9;

void setup() {
  pinMode(motorPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  // 2 sekundy na minimum
  analogWrite(motorPin, 0);
  Serial.println("Predkosc: MINIMUM");
  delay(5000);

  // 2 sekundy na maksimum
  analogWrite(motorPin, 255);
  Serial.println("Predkosc: MAXIMUM");
  delay(5000);

}