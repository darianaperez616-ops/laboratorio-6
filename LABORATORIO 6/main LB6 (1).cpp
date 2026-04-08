#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Configuración del LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pines
const int TRIG = 9;
const int ECHO = 10;
const int LED = 13;
const int BUZZ = 8;

const int ALERTA_CM = 20; // Distancia de alerta

// Función para medir distancia
long medirDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long dur = pulseIn(ECHO, HIGH, 30000); // Timeout 30ms

  if (dur == 0) return -1;

  return (dur * 0.0343) / 2;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZ, OUTPUT);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("HC-SR04 Listo");
  delay(1500);

  lcd.clear();
}

void loop() {
  long dist = medirDistancia();

  // Primera línea
  lcd.setCursor(0, 0);
  lcd.print("Distancia:    ");

  // Segunda línea
  lcd.setCursor(0, 1);

  if (dist < 0) {
    lcd.print("Sin objeto    ");
    digitalWrite(LED, LOW);
    digitalWrite(BUZZ, LOW);
  } else {
    lcd.print(dist);
    lcd.print(" cm      "); // espacios para limpiar

    Serial.println(dist);

    bool alerta = (dist < ALERTA_CM);

    digitalWrite(LED, alerta);
    digitalWrite(BUZZ, alerta);
  }

  delay(300);
}