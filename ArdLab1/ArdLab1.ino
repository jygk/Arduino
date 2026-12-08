#include <TimerOne.h>
const int buttonPin = 13; // Кнопка переключения режимов
int buttonState = HIGH;
int lastButtonState = HIGH;
bool buttonPressed = false;
int mode = 0; // Текущий режим
unsigned long previousMillis = 0;
const long interval = 500; // Интервал мигания
bool state = false;
volatile int currentLED = 2;
void setup() {

  Serial.begin(9600);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  Timer1.initialize(100000);
  Timer1.attachInterrupt(timerISR);
}

void loop() {
  int reading = digitalRead(buttonPin);
  if (reading == LOW && lastButtonState == HIGH && !buttonPressed) {
    delay(50);
    mode = (mode + 1) % 3;
    Serial.print(mode);
    buttonPressed = true;
  } else if (reading == HIGH) {
    buttonPressed = false;
  }
  lastButtonState = reading;
  switch (mode) {
    case 0:
      modeBlink();
      break;
    case 1:
      break;
    case 2:
      modeAlternate();
      break;
  }
}

void modeBlink() {
  static bool state = false;
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    state = !state;
    for (int i = 2; i <= 12; i++) {
      digitalWrite(i, state ? HIGH : LOW);
    }
  }
}

void modeAlternate() {
  digitalWrite(2, LOW);
  digitalWrite(3, HIGH);
  digitalWrite(4, LOW);
  digitalWrite(5, HIGH);
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
  digitalWrite(10, LOW);
  digitalWrite(11, HIGH);
  digitalWrite(12, LOW);
  delay(100);

  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, HIGH);
  digitalWrite(5, LOW);
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
  digitalWrite(10, HIGH);
  digitalWrite(11, LOW);
  digitalWrite(12, HIGH);
  delay(100);
}
void timerISR() {
  if (mode == 1) {
    modeWave();
  }
}
void modeWave() {
  for (int i = 2; i <= 12; i++) {
    digitalWrite(i, LOW);
  }
  digitalWrite(currentLED, HIGH);
  currentLED++;
  if (currentLED > 12) {
    currentLED = 2;
  }
}

