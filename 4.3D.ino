#include <Arduino.h>
#include "SAMDTimerInterrupt.h"
#include "DHT.h"

#define BUTTON_PIN   2
#define LED1_PIN     4
#define LED2_PIN     5
#define LED3_PIN     6
#define DHTPIN       7
#define TRIG_PIN     8
#define ECHO_PIN     9

#define DHTTYPE DHT11   
DHT dht(DHTPIN, DHTTYPE);

SAMDTimer ITimer(TIMER_TC3);
volatile bool timerFlag = false;

volatile bool buttonPressed = false;
volatile bool tempTrigger = false;
volatile bool distanceTrigger = false;

void buttonISR() {
  buttonPressed = true;
}

void TimerHandler() {
  timerFlag = true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  dht.begin();

  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

  if (ITimer.attachInterruptInterval(1000000, TimerHandler)) {
    Serial.println("Timer started (1s interval)");
  } else {
    Serial.println("Timer failed!");
  }

  Serial.println("System initialized (Button + DHT + Ultrasonic + Timer)");
}

void loop() {
  if (buttonPressed) {
    buttonPressed = false;
    digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
    Serial.println("Button pressed → LED1 toggled");
  }

  if (timerFlag) {
    timerFlag = false;

    digitalWrite(LED3_PIN, !digitalRead(LED3_PIN));
    Serial.println("Timer → LED3 toggled");

    float temp = dht.readTemperature();
    if (!isnan(temp)) {
      Serial.print("Temperature: ");
      Serial.print(temp);
      Serial.println(" °C");

      if (temp > 30) { 
        digitalWrite(LED2_PIN, !digitalRead(LED2_PIN));
        Serial.println("Temp > 30°C → LED2 toggled");
      }
    } else {
      Serial.println("DHT read failed!");
    }

    long duration, distance;
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);
    duration = pulseIn(ECHO_PIN, HIGH);
    distance = duration * 0.034 / 2;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance < 10) { 
      Serial.println("Ultrasonic trigger → Object detected within 10cm");
    }
  }
}