
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "../asset/bitmap.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET_PIN -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN);

// variables of the device 
enum DeviceState {
  IDLE,
  TEMPERATURE,
  POTENTIOMETER
};
DeviceState state = IDLE; // Current state of the device
String admin = "yannis"; // Admin name
// obstacle sensor
int obstacle_pin = 14;
int last_state_mouvement = 0;
 static unsigned long lastDetectionTime = 0;  

// chrismas variavbles
unsigned long last_chrismas = 0;

// potentiometer
int potentimeter_pin = 33;
unsigned long potentiometer_time = analogRead(potentimeter_pin) * 10;
bool potentiometer_active = false;

// Variables  animn    
int player_x = 64; 
int player_y = 32;
int is_repeated = 0;
const int frame_delay = 150; // Délai entre les frames (ms)

// luminosity variables
int last_luminosity = 0;
// Define  anim
struct Animation {
  const uint8_t* const* frame;
  int count;
  int dx;
};
Animation last_animation = {nullptr, 0, 0};
const Animation animations[] = {
  {walk_left_player_frames, walk_left_frame_count, -2},
  {walk_right_player_frames, walk_right_frame_count, 2},
  {attack_left_player_frames, attack_left_frame_count, 0},
  {attack_right_player_frames, attack_right_frame_count, 0},
  {dash_left_player_frames, dash_left_frame_count, -4},
  {dash_right_player_frames, dash_right_frame_count, 4},
  {idle_back_player_frames, idle_back_frame_count, 0},
  {idle_front_player_frames, idle_front_frame_count, 0},
  {idle_left_player_frames, idle_left_frame_count, 0},
  {idle_right_player_frames, idle_right_frame_count, 0}
};

const int NB_ANIMS = sizeof(animations) / sizeof(animations[0]);

// temperature and humidity variables
float temperature = 0;
float humidity = 0;
float feeled_temperature = 0;
unsigned long last_dht_time = 0;


//buton 
unsigned long lastButtonTime = 0;
#define BUTTON_PIN 18

// led variables 
const int ledPin_light = 2;
const int ledPin_mouvement = 19;
// buzzer pasive 

int buzzerPin = 13; // Pin du buzzer passif
int mouvementBuzzerPin = 32;
const int lightSensorPin = 35;
DHT dht(4, DHT11);  


void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ledPin_light, OUTPUT);
  pinMode(ledPin_mouvement, OUTPUT);
  pinMode(obstacle_pin, INPUT_PULLDOWN );
  pinMode(buzzerPin, OUTPUT);
  pinMode(lightSensorPin, INPUT);
  dht.begin();  // Initialize DHT  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Échec de l'initialisation de l'écran OLED !"));
    for(;;);
  }
  display.clearDisplay();
  randomSeed(analogRead(0));  // Initialise le générateur aléatoire
}


int play_animation( const Animation& a) {
  for (int frame = 0; frame < a.count; frame++) {
    display.clearDisplay();
    display.drawBitmap(player_x, player_y, a.frame[frame],32, 32, WHITE);
    display.display();
    player_x = constrain(player_x + a.dx, 0, SCREEN_WIDTH - 32);

    delay(frame_delay);
  }
  last_animation = a;
  return 0;
}


int play_danger_temperature() {
  for (int i = 0; i < 5; i++) {
    tone(buzzerPin, 2093, 200);
    tone(buzzerPin,2793,200 );
    tone(buzzerPin, 2349, 200);
  }
  return 0;
}

int read_temperature() {
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  feeled_temperature = dht.computeHeatIndex(temperature, humidity, false);
  if (temperature > 30) {
    play_danger_temperature();
  }
  return 0;
}



int play_chrismas(){
  tone(buzzerPin, 311.13, 500); 
  digitalWrite(ledPin_light, HIGH); // Turn on the LED if luminosity is low
  delay(1000); // Wait for 500 milliseconds
  tone(buzzerPin, 277.18, 500); 
  tone(buzzerPin, 277.18, 500);
  digitalWrite(ledPin_light, LOW); 
  delay(1000);
  tone(buzzerPin, 311.13, 500); 
  tone(buzzerPin, 329.63, 500); 
  digitalWrite(ledPin_light, HIGH); 
  delay(1000);
  tone(buzzerPin, 311.13, 500); 
  tone(buzzerPin, 277.18, 500); 
  digitalWrite(ledPin_light, LOW); 
  delay(1000);
  tone(buzzerPin, 246.94, 500); 
  tone(buzzerPin, 233.08, 500); 
  digitalWrite(ledPin_light, HIGH);
  delay(1000);
  tone(buzzerPin, 246.94, 500);
  return 0;
}

int read_luminosity() {
  int actual_luminosity = analogRead(lightSensorPin); // Read the value from the light sensor
  Serial.print("Luminosité: ");
  Serial.println(actual_luminosity);
  Serial.printf("last luminosity : %d /n", last_luminosity);
  if (actual_luminosity > 3000) {
    digitalWrite(ledPin_light, HIGH);
    if (last_luminosity < 3000){
      play_chrismas();
    }
    digitalWrite(ledPin_light, HIGH);
  } 
  else {
    digitalWrite(ledPin_light, LOW); // Turn off the LED if luminosity is sufficient
  }
  last_luminosity = actual_luminosity;
  return actual_luminosity;
}

int test_mouvement() {
  int actual_state = digitalRead(obstacle_pin);

  Serial.println("mouv sensor");
  Serial.println(digitalRead(obstacle_pin));
  if (actual_state == 1 && last_state_mouvement == 0) {
    potentiometer_active = true;
    lastDetectionTime = millis(); // update detection
    digitalWrite(ledPin_mouvement, HIGH); 
    tone(mouvementBuzzerPin, 749,200); 
    tone(mouvementBuzzerPin, 850,200);
    last_state_mouvement = actual_state; 
    return true;
  } 
  if (actual_state == 1 && last_state_mouvement == 1){
    potentiometer_active = true;
    lastDetectionTime = millis();
    digitalWrite(ledPin_mouvement, HIGH); 
    last_state_mouvement = actual_state; 
    return true;
  }
  else if (millis() - lastDetectionTime > potentiometer_time) {
    digitalWrite(ledPin_mouvement, 0);
    noTone(mouvementBuzzerPin);
    potentiometer_active = false;
  }
  last_state_mouvement = actual_state;
  return false;
}


void loop() {
  if (digitalRead(BUTTON_PIN) == LOW && millis() - lastButtonTime > 200) {
    lastButtonTime = millis();
    switch (state) {
      case IDLE:
        state = TEMPERATURE;
        Serial.println("Passage en mode TEMPERATURE");
        break;
      case TEMPERATURE:
        state = POTENTIOMETER;
        Serial.println("Passage en mode potentiometre");
        break;
      case POTENTIOMETER:
        state = IDLE;
        Serial.println("mode idle");
    }
  }
  if (millis() - last_dht_time > 2000) { // Read every 2seconds
      read_temperature();
      read_luminosity();
      last_dht_time = millis();
  }


  if (state == IDLE){
    int anim_index = random(0, NB_ANIMS);
    const Animation& anim = animations[anim_index];
    if ((last_animation.frame == walk_right_player_frames || last_animation.frame == walk_left_player_frames) && is_repeated <= 2) {
      play_animation(last_animation);
      is_repeated++;
    }
    else{
      is_repeated = 0;
      play_animation(anim);
    }
  }


  if (state == TEMPERATURE) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(32, 0);
    display.println("Salut!  " + admin);
    display.println(" ");
    display.print("Temp: ");
    display.print(temperature);
    display.println(" C");
    display.print("Humidity: ");
    display.print(humidity);
    display.println(" %");
    display.print("Feels like: ");
    display.print(feeled_temperature);
    display.println(" C");
    display.display();
  }
  if (state == POTENTIOMETER){
    potentiometer_time = analogRead(potentimeter_pin) * 10;
    unsigned long ecoule = (millis() - lastDetectionTime);
    unsigned long remaning_time = 0;
    if (ecoule < potentiometer_time)
    {
      remaning_time = potentiometer_time - ecoule;
    }
    display.clearDisplay();
    display.setTextSize(1.1);
    display.setTextColor(WHITE);
    display.setCursor(16,0);
    display.println("Potentiometer mode");
    display.setTextSize(1);
    display.println("choose the mouvement sensor duration");
    display.setTextSize(1);
    display.print(potentiometer_time / 1000);
    display.println(" sec");
    display.print("time remaning : ");
    display.print(remaning_time / 1000);
    display.println(" sec");
    display.display();

    

    test_mouvement();
  }
}




