#define LED_COUNT 11 
#define BUTTON_PIN 13 
#define BUZZER_PIN A4 
int ledPins[LED_COUNT] = {2,3, 4, 5, 6, 7, 8, 9, 10,11,12}; 
int targetLed; int runningLed = 0; 
int delayTime = 500; // Скорость движения змейки 
const int initialDelayTime = 500; // Начальная скорость 
bool gameActive = true; 
unsigned long lastUpdateTime = millis(); 
unsigned long lastButtonPressTime = 0; 
const int debounceDelay = 50;
void setup() { 
pinMode(BUTTON_PIN, INPUT_PULLUP); 
pinMode(BUZZER_PIN, OUTPUT); 
for (int i = 0; i < LED_COUNT; i++) { 
pinMode(ledPins[i], OUTPUT); 
} 
randomSeed(analogRead(0)); 
startNewRound(); 
}
void loop() { 
digitalWrite(ledPins[targetLed], HIGH);
if (millis() - lastUpdateTime >= delayTime) {
	    lastUpdateTime = millis();
    		if (runningLed != targetLed) {
        			digitalWrite(ledPins[runningLed], LOW);
   		 }
   		runningLed = (runningLed + 1) % LED_COUNT;
    		if (runningLed != targetLed) {
        			digitalWrite(ledPins[runningLed], HIGH);
   		}
	}

	if (digitalRead(BUTTON_PIN) == HIGH) {
 	   if (millis() - lastButtonPressTime > debounceDelay) {
 	       lastButtonPressTime = millis();
 	       checkWin();
 	   }
	} 
}
void startNewRound() { 
digitalWrite(ledPins[targetLed], LOW);
delay(1000); 
targetLed = random(LED_COUNT); 
runningLed = 0; 
digitalWrite(ledPins[targetLed], HIGH); delay(1000); 
}
void checkWin() { 
if (runningLed == targetLed) { 
win(); 
} else { 
lose();
} 
}
void win() { 
int melody[] = { 262, 330, 392, 523 }; 
int noteDurations[] = { 200, 200, 200, 400 };
for (int i = 0; i < 4; i++) {
  	  tone(BUZZER_PIN, melody[i], noteDurations[i]);
 	   delay(noteDurations[i] * 1.3);
	}
	noTone(BUZZER_PIN);

	delayTime = max(50, delayTime - 50); // Ускоряем змейку, но не ниже 50 мс
	startNewRound();
}
void lose() { 
int melody[] = { 523, 392, 330, 262 };
int noteDurations[] = { 200, 200, 200, 400 }; 
for (int i = 0; i < 4; i++) {
tone(BUZZER_PIN, melody[i], noteDurations[i]); 
delay(noteDurations[i] * 1.3); 
} 
noTone(BUZZER_PIN); 
for (int i = 0; i < 3; i++) { 
for (int j = 0; j < LED_COUNT; j++) { 
digitalWrite(ledPins[j], HIGH); 
} 
delay(200); 
for (int j = 0; j < LED_COUNT; j++) { 
digitalWrite(ledPins[j], LOW); } delay(200);
 		}
delayTime = initialDelayTime; // Сбрасываем скорость при проигрыше
	startNewRound();
 
}
