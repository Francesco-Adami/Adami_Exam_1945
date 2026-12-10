# 1945

## Game Description

Vertical scrolling shoot 'em up inspired by **1945**, developed in **C (C11 / C99)** using **Raylib 6.2** for the AIV 3rd-year C Programming exam.

### Features
- **Level & Rendering**: `640x480` @ `60 FPS`, vertical scrolling ocean with non-overlapping randomized islands, single texture atlas (`assets/1945_atlas.png`), and custom window icon.
- **Player**: 8-way normalized movement, 3-frame propeller animation, cooldown-based shooting, HUD with life icons, 18-segment energy bar and score, plus 3-second control lock and invulnerability blink upon losing a life.
- **Enemies & AI**: 3 enemy types (`Fighter`, `ZigZag`, `Bomber`) with wave-scaled spawning, distinct movement patterns (straight, sinusoidal, heavy bomber), and distinct firing patterns (straight, player-aimed, 3-way spread).
- **Object Pooling**: Pre-allocated entity pools built on `aiv-collections` (`aiv_vector_t`) for bullets, enemies, explosions, and islands with zero runtime reallocations.
- **Collisions & Explosions**: AABB rectangle collision handling for all 4 interactions (`Bullet <-> Bullet`, `Player Bullet -> Enemy`, `Enemy Bullet -> Player`, `Enemy <-> Player`) with 6-frame animated explosions.
- **Audio**: Looping menu and stage music tracks (with pause/resume support) and polyphonic sound effects (`player_shoot`, `explosion`, `player_hurt`, `UI_Select`, `UI_Confirm`).
- **Menus & Screens**: Splash screen with navigable main menu (`Play`, `Options`, `Credits`, `Scoring`, `Quit`), pause overlay, and Game Over screen with score and high-score tracking.

## User Guide

### Running the Game
1. Download the latest release package from GitHub Releases (or build from source).
2. Run `exam_1945.exe` (keep `raylib.dll` and the `assets/` folder in the same directory).

### Controls
- **Arrow Keys / WASD**: Move player aircraft / navigate menu
- **Space**: Shoot (hold) / confirm selection
- **Enter**: Confirm menu selection / restart from Game Over
- **P**: Pause / resume gameplay
- **ESC**: Quit

## Developer Guidelines

### Prerequisites
- **CMake** (>= 3.16)
- **C11 / C99 compiler** (MSVC / Visual Studio, Clang, or GCC)
- **Git**

### Project Structure
- `include/` – Public module headers (`game_core` and frontend)
- `src/` – Implementation files, split automatically by CMake:
  - `game_core` (headless gameplay logic, unit-tested without linking Raylib runtime): `background.c`, `bullet.c`, `collision.c`, `enemy.c`, `explosion.c`, `game_state.c`, `game_utils.c`, `player.c`, `pool.c`
  - Frontend (`FRONTEND_ONLY_FILES` in `CMakeLists.txt`, Raylib-dependent): `audio.c`, `input.c`, `main.c`, `renderer.c`, `sprites.c`
- `tests/` – 26 headless unit tests built with `aiv-unit` and executed via CTest
- `assets/` – Sprite atlas (`1945_atlas.png`), audio tracks and SFX (`assets/audio/`), and fonts
- `external/` – Third-party and course libraries (`raylib` 6.2, `aiv-collections`, `aiv-unit`)

### Build & Run (CMake)
```powershell
cmake -B build
cmake --build build --config Release
.\build\Release\exam_1945.exe
```
`raylib.dll` and `assets/` are automatically copied next to the built executable in the `POST_BUILD` step.

### Run Unit Tests
```powershell
ctest --test-dir build -C Release --output-on-failure
```

### Guidelines
- Target resolution: `640x480` @ `60 FPS`.
- Every dynamic allocation or resource load must have a matching deallocation/unload (`pool_destroy`, `renderer_destroy`, `audio_destroy`, `UnloadImage`).
- Keep gameplay logic inside `game_core` decoupled from Raylib rendering/audio so it remains headless and unit-testable. Any new Raylib-dependent `.c` file should be added to `FRONTEND_ONLY_FILES` in `CMakeLists.txt`.

## Demo Video & Release

- **Release**: *(Add link to GitHub Release with playable binaries)*
- **Demo Video**: *(Add link to final gameplay video)*
