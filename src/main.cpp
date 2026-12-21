#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "../asset/bitmap.h"

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET_PIN -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN);

// Variables  animn    
int player_x = 64; 
int player_y = 32;
int is_repeated = 0;
const int frame_delay = 150; // Délai entre les frames (ms)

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

void setup() {
  Serial.begin(115200);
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


void loop() {
  int anim_index = random(0, NB_ANIMS);
  const Animation& anim = animations[anim_index];
  if ((last_animation.frame == walk_right_player_frames || last_animation.frame == walk_left_player_frames) && is_repeated <= 2) {
    play_animation(last_animation);
    is_repeated++;
  }
  is_repeated = 0;
  play_animation(anim);
}







