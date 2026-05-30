# Enhanced Snake Game — ESP32 + OLED

Classic snake game on ESP32 with SSD1306 OLED display, joystick control, and rich gameplay features. Designed for [Wokwi](https://wokwi.com) simulator.

## Hardware

| Component | Pin |
|-----------|-----|
| ESP32 DevKit | — |
| SSD1306 OLED (128×64) | SDA=21, SCL=22 |
| Analog Joystick | X=34, Y=35, SW=32 |
| Start Button | GPIO 25 |
| LB Button | GPIO 26 |
| Buzzer | GPIO 27 |

## Features

### Core
- Snake movement, food scoring, game over detection
- Speed boost (hold joystick button)
- Progressive speed increase (250ms → 60ms)

### Food System
- **Normal food**: +1 point (+2 with Bonus skill)
- **Poison food** (red X): −2 score, −2 body length; <2 body = death
- 30%–70% poison spawn rate (scales with score)

### Obstacles
- Dynamic obstacles spawn as score increases
- Max 8 obstacles, minimum 2-food interval
- Avoids spawn on snake/food/walls

### Game Modes (toggle in menu)
| Mode | Description |
|------|-------------|
| **Dark Mode** | Limited visibility radius (5→2 cells, shrinks with score) |
| **Map Walls** | Random walls (12% density), safe spawn zone |
| **AI Snake** | Enemy AI with BFS pathfinding, competes for food |
| **Skills** | Power-up items with timed effects |

### Skill System
| Skill | Duration | Effect |
|-------|----------|--------|
| **Speed** (S) | 10s | Move speed ×2 |
| **Ghost** (G) | 8s | Pass through walls, obstacles, and enemy snake |
| **Bonus** (x2) | 15s | Double points from food |

### AI Snake
- Manhattan-distance greedy + BFS safety scoring
- Avoids walls, obstacles, poison, and dead ends
- Head-to-body collision: player head hits AI = game over; AI head hits player = AI penalized (shrinks, not fatal)

### Leaderboard
- Top 5 scores stored in ESP32 NVS (Preferences)
- 3-character name entry (A–Z, 0–9, space)
- Persists across resets

### Audio
- PWM buzzer tones for: eat, poison, death, high score, skill pickup
- Non-blocking dual-tone sequencer

### States
```
MENU → COUNTDOWN (3·2·1) → PLAYING ⇄ PAUSED → GAME OVER → Name Entry → MENU
                         ↕
                        Leaderboard
```

## How to Run

### Wokwi Simulator
1. Open [Wokwi](https://wokwi.com)
2. Create new ESP32 project
3. Copy `snake-game.ino` as `sketch.ino`
4. Copy `diagram.json` for wiring
5. Add libraries via `libraries.txt`: **Adafruit SSD1306**, **Adafruit GFX Library**
6. Start simulation

### Physical Hardware
1. Wire components per pin table above
2. Install required libraries in Arduino IDE
3. Upload `snake-game.ino` to ESP32

## Controls

| Input | Action |
|-------|--------|
| Joystick ↑↓←→ | Move snake / Navigate menus |
| Joystick Button | Speed boost (hold) / Toggle mode (menu) / Confirm char (name entry) |
| START Button | Start game / Pause / Confirm |
| LB Button | View leaderboard |

## Dependencies

- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit_GFX_Library)
- ESP32 Arduino Core (built-in: Wire, Preferences)

## License

MIT — see [LICENSE](LICENSE)
