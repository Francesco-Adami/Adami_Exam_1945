# 1945

## Game Description

Vertical scrolling shoot 'em up inspired by **1945**, developed in **C (C99)** using **Raylib 6.2** for the AIV 3rd-year C Programming exam.

## User Guide

### Running the Game
1. Download the latest release package from GitHub Releases (or build from source).
2. Run `exam_1945.exe` (keep `raylib.dll` and the `assets/` folder in the same directory).

### Controls
- **Arrow Keys / WASD**: Move player aircraft *(WIP)*
- **Space**: Shoot *(WIP)*
- **ESC**: Quit

## Developer Guidelines

### Prerequisites
- C99 compiler (MSVC / Visual Studio or Clang)
- CMake 3.16+
- Git

### Project Structure
- `include/` – Game headers
- `src/` – Game source files
- `tests/` – Unit tests (`aiv-unit` / `clove-unit`)
- `assets/` – Sprites, audio, and fonts
- `external/` – Third-party and course libraries (`raylib` 6.2, `aiv-collections`, `aiv-unit`)

### Build & Run (CMake)
```powershell
cmake -B build
cmake --build build --config Release
.\build\Release\exam_1945.exe
```

### Run Unit Tests
```powershell
ctest --test-dir build -C Release --output-on-failure
```

### Guidelines
- Target resolution: `640x480` @ `60 FPS`.
- Every dynamic memory allocation must have a matching deallocation.
- Keep game logic decoupled from rendering where possible so it can be unit-tested.

## Demo Video & Release

- **Release**: *(Add link to GitHub Release with playable binaries)*
- **Demo Video**: *(Add link to final gameplay video)*
