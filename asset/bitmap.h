// Fichier : bitmaps.h
// Déclarations des bitmaps pour l'écran OLED

#ifndef BITMAPS_H  // Protection 
#define BITMAPS_H

#include <Arduino.h>
#include <vector>

// Tableau frames
extern const uint8_t* const walk_left_player_frames[];
extern const int walk_left_frame_count;

extern const uint8_t* const walk_right_player_frames[];
extern const int walk_right_frame_count;


extern const  uint8_t* const attack_left_player_frames[];
extern const int attack_left_frame_count;

extern const uint8_t* const attack_right_player_frames[];
extern const int attack_right_frame_count;

extern const uint8_t* const dash_right_player_frames[];
extern const int dash_right_frame_count;

extern const uint8_t* const dash_left_player_frames[];
extern const int dash_left_frame_count;

extern const uint8_t* const idle_back_player_frames[];
extern const int idle_back_frame_count;

extern const uint8_t* const idle_front_player_frames[];
extern const int idle_front_frame_count;

extern const uint8_t* const idle_left_player_frames[];
extern const int idle_left_frame_count;

extern const uint8_t* const idle_right_player_frames[];
extern const int idle_right_frame_count;

#endif  // BITMAPS_H