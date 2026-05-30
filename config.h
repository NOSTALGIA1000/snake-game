/*
 * Enhanced Snake Game - Configuration
 * Platform: ESP32 + SSD1306 OLED + Joystick + Buttons + Buzzer
 */
#ifndef SNAKE_CONFIG_H
#define SNAKE_CONFIG_H

// ============================================================
// LIBRARIES
// ============================================================
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <Preferences.h>

// ============================================================
// CONFIGURATION
// ============================================================

// Display
constexpr uint8_t OLED_ADDR = 0x3C;
constexpr uint8_t SCR_W = 128;
constexpr uint8_t SCR_H = 64;
constexpr uint8_t HUD_H = 8;
constexpr uint8_t CELL = 6;
constexpr uint8_t COLS = 20;
constexpr uint8_t ROWS = 9;
constexpr uint8_t GRID_X = (SCR_W - COLS * CELL) / 2;
constexpr uint8_t GRID_Y = HUD_H;

// Pins (ESP32 DevKit)
constexpr uint8_t JOY_X = 34;
constexpr uint8_t JOY_Y = 35;
constexpr uint8_t JOY_SW = 32;
constexpr uint8_t BTN_START = 25;
constexpr uint8_t BTN_LB = 26;
constexpr uint8_t BUZZER = 27;

// Game timing
constexpr uint16_t BASE_IV = 250;
constexpr uint16_t MIN_IV = 60;
constexpr uint16_t IV_STEP = 12;
constexpr uint8_t INIT_LEN = 3;
constexpr uint8_t MAX_OBS = 8;
constexpr uint8_t OBS_EVERY = 5;
constexpr uint8_t POISON_PCT = 30;
constexpr uint8_t MIN_LEN = 2;

// Dark mode
constexpr uint8_t DARK_RADIUS = 4;
constexpr uint8_t DARK_SCORE_THRESHOLD = 10;

// Random map
constexpr uint8_t MAP_WALL_DENSITY = 12;  // % of cells as walls
constexpr uint8_t MAP_SAFE_RADIUS = 3;    // clear zone around snake spawn

// AI snake
constexpr int8_t AI_START_X = COLS - 3;
constexpr int8_t AI_START_Y = ROWS - 1;

// States
enum GameState : uint8_t {
  ST_MENU, ST_COUNTDOWN, ST_PLAYING, ST_PAUSED, ST_OVER, ST_LB
};

enum Direction : uint8_t { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

// Game mode flags (bitmask)
constexpr uint8_t MODE_DARK  = 0x01;
constexpr uint8_t MODE_MAP   = 0x02;
constexpr uint8_t MODE_AI    = 0x04;
constexpr uint8_t MODE_SKILL = 0x08;

// Skill system
constexpr uint8_t SKILL_CHANCE = 15;        // 15% spawn chance after eating food
constexpr uint16_t SK_SPEED_DUR = 10000;    // 10 seconds
constexpr uint16_t SK_GHOST_DUR = 8000;     // 8 seconds
constexpr uint16_t SK_BONUS_DUR = 15000;    // 15 seconds
constexpr uint8_t MAX_ACTIVE_SKILLS = 3;
constexpr uint8_t MENU_ITEM_COUNT = 4;

enum SkillType : uint8_t { SK_NONE, SK_SPEED, SK_GHOST, SK_BONUS };
constexpr uint8_t SKM_SPEED = 0x01;
constexpr uint8_t SKM_GHOST = 0x02;
constexpr uint8_t SKM_BONUS = 0x04;

// Tones (Hz)
constexpr uint16_t T_EAT = 880;
constexpr uint16_t T_POISON = 220;
constexpr uint16_t T_DIE = 150;
constexpr uint16_t T_START = 660;
constexpr uint16_t T_HS = 1047;
constexpr uint16_t T_SKILL = 1200;

// ============================================================
// FORWARD DECLARATIONS
// ============================================================
struct MapGenerator;
struct SkillItem;

#endif // SNAKE_CONFIG_H
