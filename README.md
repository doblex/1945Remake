# 1945Remake

A C implementation of the classic arcade game **1945**, developed as an academic examination project.

The objective of this project is to recreate the original 1945 arcade experience, reproducing its core gameplay mechanics in a playable prototype using [raylib](https://www.raylib.com/).

> **Project status:** Playable prototype — Windows only.

## Table of Contents

- [About the Project](#about-the-project)
- [Game Features](#game-features)
- [Getting Started](#getting-started)
- [User Guide](#user-guide)
  - [Controls](#controls)
  - [Gameplay](#gameplay)
  - [Health and Fuel](#health-and-fuel)
  - [Enemies and Bosses](#enemies-and-bosses)
  - [Power-ups](#power-ups)
  - [Scoring](#scoring)
- [Developer Guide](#developer-guide)
  - [Technology Stack](#technology-stack)
  - [Project Structure](#project-structure)
  - [Building the Project](#building-the-project)
  - [Architecture Overview](#architecture-overview)
- [Limitations](#limitations)
- [License](#license)

---

## About the Project

1945Remake is an academic project that aims to recreate the original 1945 arcade game.

The game belongs to the vertical scrolling shoot-'em-up genre. The player controls a fighter aircraft, moves through the playing area, shoots incoming enemies and attempts to survive for as long as possible.

The current implementation is a playable prototype featuring player movement, shooting, enemy spawning, boss encounters, health and fuel management, power-ups, and scoring.

The game follows an endless-run structure: there is no predefined final level. The player's objective is to achieve the highest possible score while surviving incoming enemies and managing available resources.

## Game Features

The current prototype includes:

- Player-controlled aircraft with directional movement.
- Projectile-based shooting.
- Multiple standard enemy aircraft types.
- Boss encounters.
- Randomized enemy spawning.
- Health and fuel management.
- Health-restoring power-up.
- Score tracking.
- Main menu and gameplay screens.
- 60 FPS target frame rate.

## Getting Started

### Requirements

To run the game, use a Windows environment.

The game uses raylib, which is already included in the repository. No separate raylib installation is required.

To build the project from source, the following development tools are used:

| Requirement | Version / Tool |
|---|---|
| Operating system | Windows |
| Programming language | C |
| Compiler | Microsoft Visual C (MSVC) |
| IDE | Visual Studio Code |
| Build system | CMake 4.5.1 |
| Graphics and game library | raylib 6.2 |

### Downloading the project

Clone the repository:

```bash
git clone https://github.com/doblex/1945Remake.git
```

Move into the project directory:

```bash
cd 1945Remake
```

Alternatively, download the repository as a ZIP archive from GitHub and extract it.

### Running the game

The repository is configured to build the executable and copy the required resources and raylib DLL alongside it.

After a successful build, run the generated `GameApp.exe` from its output directory.

## User Guide

### Controls

The game uses keyboard controls.

| Key | Action |
|---|---|
| W | Move aircraft up |
| A | Move aircraft left |
| S | Move aircraft down |
| D | Move aircraft right |
| SPACE | Shoot |
| UP | Navigate menu upwards |
| DOWN | Navigate menu downwards |
| ENTER | Confirm menu selection |

### Gameplay

The objective is to survive for as long as possible while destroying incoming enemy aircraft.

The player controls an aircraft that can move around the playing area and fire projectiles.

Enemies spawn at randomized intervals and move towards the player. Different enemy types provide variation in encounters, while boss enemies introduce more challenging encounters.

The game is an endless run. The session ends when the player's health or fuel reaches zero.

### Health and Fuel

The player starts with:

- **Health:** 5 points.
- **Fuel:** 200 units.

Both resources are essential to survival.

- Health represents the player's ability to withstand damage.
- Fuel is a limited resource that must be managed during gameplay.

When either health or fuel reaches zero, the current run ends.

### Enemies and Bosses

The game includes three standard enemy aircraft types and a boss enemy type.

Standard enemies spawn at randomized intervals.

Boss encounters are triggered after the player destroys 30 standard enemies.

Destroying enemies rewards the player with score points.

### Power-ups

The prototype currently implements one power-up.

**Health Power-up**

Collecting this power-up restores one health point.

Power-ups provide an opportunity to recover health and extend the current run.

### Scoring

The player earns points by destroying enemies.

| Target | Points |
|---|---:|
| Standard enemy | 100 |
| Boss | 1,000 |

The score reflects the player's performance during the current run.

---

## Developer Guide

This section describes the development environment, repository organization, and build procedure.

### Technology Stack

The project uses the following technologies:

- **C:** Main programming language.
- **raylib 6.2:** Graphics, window management, input handling and game-related functionality.
- **CMake 4.5.1:** Project configuration and build system.
- **MSVC:** C compiler.
- **Visual Studio Code:** Development environment.

raylib is bundled inside the repository under `lib/`. The project links against the bundled `raylibdll` library and deploys `raylib.dll` alongside the generated executable.

### Project Structure

The repository is organized into the following main directories:

```text
1945Remake/
│
├── include/       # Header files
│
├── lib/           # Bundled raylib library and DLL
│
├── resources/     # Game assets and resources
│
├── src/           # C source files
│
├── CMakeLists.txt # CMake build configuration
│
└── README.md      # Project documentation
```

#### Directory responsibilities

| Directory | Description |
|---|---|
| `include/` | Header files containing declarations, shared definitions and interfaces. |
| `lib/` | Bundled external library files, including raylib. |
| `resources/` | Game resources required at runtime. |
| `src/` | Application and gameplay implementation. |

### Building the Project

The project uses CMake to configure and build the executable.

Make sure CMake and the MSVC compiler are available in your development environment.

#### 1. Configure the project

From the repository root, execute:

```bash
cmake -S . -B build
```

This creates the build directory and generates the build configuration using the available CMake generator.

#### 2. Build the executable

Execute:

```bash
cmake --build build --config Release
```

CMake compiles the source files and generates the `GameApp` executable.

The post-build commands configured in `CMakeLists.txt` automatically:

- Copy `raylib.dll` into the executable output directory.
- Copy the `resources/` directory into the executable output directory.

These steps ensure that the required runtime library and game resources are available alongside the executable.

#### 3. Run the game

Locate `GameApp.exe` in the generated build output directory and execute it.

**Note:** The executable must remain alongside the copied `raylib.dll` and `resources/` directory for the configured runtime layout to work correctly.

### Architecture Overview

The application is written in C and organized into separate source and header modules.

The main application entry point is responsible for initializing the game window and managing transitions between the main menu and gameplay.

The application uses a target frame rate of 60 FPS.

The main application flow consists of:

1. Game initialization.
2. Splash screen.
3. Main menu.
4. Gameplay.
5. Return to the main menu or application exit.

Gameplay functionality is separated into dedicated modules, including player management, enemy management and game-state handling.

The game systems follow separate update, drawing and resource-unloading responsibilities, helping keep gameplay logic organized.

The main build configuration is defined in `CMakeLists.txt`.

---

## Limitations

1945Remake is currently a playable prototype and should not be considered a complete recreation of the original arcade game.

Current limitations include:

- Windows is the only supported platform.
- The gameplay and implemented systems represent a prototype.
- The current implementation includes only one power-up type.
- The game uses an endless-run structure rather than a complete reproduction of the original game's progression.

Additional features and refinements may be introduced as the project evolves.

## License

This project does not currently include a license.

All rights are reserved by default. No permission to use, modify, distribute or redistribute this software is granted through an open-source license.
