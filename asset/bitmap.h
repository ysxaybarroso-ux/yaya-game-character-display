// Fichier : bitmaps.h
// Déclarations des bitmaps pour l'écran OLED

#ifndef BITMAPS_H  // Protection 
#define BITMAPS_H

#include <Arduino.h>

extern const uint8_t epd_bitmap_attack_right_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame7[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame8[] PROGMEM;
extern const uint8_t epd_bitmap_attack_right_player_frame9[] PROGMEM;


extern const uint8_t epd_bitmap_attack_left_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame7[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame8[] PROGMEM;
extern const uint8_t epd_bitmap_attack_left_player_frame9[] PROGMEM;


extern const uint8_t epd_bitmap_dash_right_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_dash_right_player_frame7[] PROGMEM;

extern const uint8_t epd_bitmap_dash_left_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_dash_left_player_frame7[] PROGMEM;

extern const uint8_t epd_bitmap_idle_back_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_idle_back_player_frame7[] PROGMEM;

extern const uint8_t epd_bitmap_idle_front_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame6[] PROGMEM;
extern const uint8_t epd_bitmap_idle_front_player_frame7[] PROGMEM;

extern const uint8_t epd_bitmap_idle_left_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_idle_left_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_idle_left_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_idle_left_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_idle_left_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_idle_left_player_frame6[] PROGMEM;

extern const uint8_t epd_bitmap_idle_right_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_idle_right_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_idle_right_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_idle_right_player_frame4[] PROGMEM;
extern const uint8_t epd_bitmap_idle_right_player_frame5[] PROGMEM;
extern const uint8_t epd_bitmap_idle_right_player_frame6[] PROGMEM;

extern const uint8_t epd_bitmap_walk_right_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_walk_right_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_walk_right_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_walk_right_player_frame4[] PROGMEM;

extern const uint8_t epd_bitmap_walk_left_player_frame1[] PROGMEM;
extern const uint8_t epd_bitmap_walk_left_player_frame2[] PROGMEM;
extern const uint8_t epd_bitmap_walk_left_player_frame3[] PROGMEM;
extern const uint8_t epd_bitmap_walk_left_player_frame4[] PROGMEM;

// Tableau frames
extern const uint8_t* animation_frames[];
extern const int frame_count;

#endif  // BITMAPS_H