#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET_PIN -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN);

void setup() {
  pinMode(2, OUTPUT); // Broche GPIO 2 en sortie (LED intégrée)
  Serial.begin(115200);
}

void loop() {
  digitalWrite(2, HIGH); // Allume la LED
  delay(1000);           // Attend 1 seconde
  digitalWrite(2, LOW);  // Éteint la LED
  delay(1000);           // Attend 1 seconde
}

int play_animation(){
  
}




