# Asteroids Porting Project

## Objective
Port this legacy embedded ARM C++ Asteroids game to run natively on Desktop Linux (x86_64).

## Tech Stack Target
- **OS:** Linux
- **Build System:** CMake
- **Graphics/Input/Audio:** SFML (or SDL2)
- **C++ Standard:** C++17 or C++20

## Refactoring Strategy
- Maintain original game logic (physics, scoring, asteroid splitting).
- Abstract and isolate all legacy ARM hardware calls (display drivers, button interrupts, timers).
- Implement a modern Hardware Abstraction Layer (HAL) for Linux using SFML.