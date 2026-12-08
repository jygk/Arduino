#include <Wire.h>   
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <OneWire.h>
#include <TimerOne.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define POT_PIN A0         // Пин аналогового потенциометра
#define CS_PIN 7           // Chip Select для MCP41010
#define TEMP_SENSOR_PIN A6 // Пин датчика температуры

volatile int potValue = 0;
volatile int potLevel = 0;
volatile float temperature = 0.0;
volatile bool updateFlag = false; 

int lastPotValue = -1; 
int lastPotLevel = -1;
float lastTemperature = -100.0;

void readSensors() {
    potValue = analogRead(POT_PIN);
    potLevel = map(potValue, 0, 1023, 0, 255);

    int sensorValue = analogRead(TEMP_SENSOR_PIN);
    float voltage = sensorValue * (5.0 / 1023.0);
    temperature = (voltage - 0.5) * 100.0; // Для MCP9700

    setPotentiometer(potLevel);
    updateFlag = true;  
}

void setup() {
    Serial.begin(9600);
    lcd.init();
    lcd.backlight();
    SPI.begin();
    pinMode(CS_PIN, OUTPUT);
    digitalWrite(CS_PIN, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Pos: ");
    lcd.setCursor(0, 1);
    lcd.print("Bri: ");
    lcd.setCursor(9, 1);
    lcd.print("T: ");

    Timer1.initialize(50000);  
    Timer1.attachInterrupt(readSensors);
}

void loop() {
    if (updateFlag) {  
        updateFlag = false;  

        if (potValue != lastPotValue) {  
            lastPotValue = potValue;
            lcd.setCursor(5, 0);
            lcd.print("    "); 
            lcd.setCursor(5, 0);
            lcd.print(potValue);
        }

        if (potLevel != lastPotLevel) {  
            lastPotLevel = potLevel;
            lcd.setCursor(5, 1);
            lcd.print("    ");
            lcd.setCursor(5, 1);
            lcd.print(potLevel);
        }

        if (temperature != lastTemperature) {  
            lastTemperature = temperature;
            lcd.setCursor(12, 1);
            lcd.print("    ");
            lcd.setCursor(12, 1);
            lcd.print(temperature, 1); 
            lcd.print((char)223); 
            lcd.print("C");
        }
    }
}

void setPotentiometer(int value) {
    digitalWrite(CS_PIN, LOW);
    SPI.transfer(0x11);
    SPI.transfer(value);
    digitalWrite(CS_PIN, HIGH);
}
