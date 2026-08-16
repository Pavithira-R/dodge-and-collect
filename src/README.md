# Dodge & Collect

A 2D top-down arcade game built in C++ with [raylib](https://www.raylib.com/), featuring multiple levels, a lives system, sprite graphics, sound effects, background music, and a full menu/pause/results flow.

## Gameplay

Move your ship around the arena, dodge the enemies, and collect gold stars to progress. Collect 3 stars to advance to the next level — each level has a different layout, obstacles, and background. You have 2 lives: get hit once and you'll flash with temporary invincibility, get hit twice and it's game over.

**Controls:**
- **WASD** or **Arrow Keys** — move
- **ESC** — pause / resume
- **M** (while paused) — return to main menu
- **TAB** — toggle fullscreen
- **ENTER** — start game / advance level / restart after game over

## Features

- Full game state machine: Menu → Playing → Paused → Level Complete → Results
- 3 distinct levels with unique backgrounds and wall obstacles
- Lives system with temporary invincibility and visual flashing feedback
- Sprite-based visuals for player, enemies, and collectibles
- Sound effects for collecting, getting hit, completing a level, winning, and losing
- Looping background music
- Proper fullscreen support with aspect-ratio-preserving scaling (renders to a virtual resolution, scaled to fit any screen size)
- Clean multi-file architecture with separated game object classes

## Tech Stack

- **C++17**
- **[raylib](https://www.raylib.com/)** — graphics, input, and audio
- **CMake** — cross-platform build system
- **MSYS2 / MinGW-w64 (UCRT64)** — compiler toolchain on Windows

## Project Structure