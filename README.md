# PacMan LandTiger LPC17xx

Pac-Man style project for the LandTiger development board based on the NXP LPC1768 microcontroller.

## Main Structure

- `Source/GraphicManager/`
  - `GM_Handler.c`: Core game logic (map management, normal pill & power pill spawning, score, lives, win/lose conditions).
  - `DrawParts.c`: Low-level drawing primitives for blocks, player and ghost on the GLCD.
  - `StartingScene.h`: Constants, initial map definition and scene configuration (dimensions, timings, graphic/game parameters).
  - `MusicManager.c`: Sound / music control (reset and change tracks depending on game state).
  - `ShortestPath.c`: Pathfinding logic (ghost chase decision towards the player).

- `Source/timer/`
  - `IRQ_timer.c`: Timer interrupt service routines (world tick, Pac-Man movement, ghost behavior, chase/frightened mode switching, timed power pill spawn).
  - `lib_timer.c` & `timer.h`: Abstraction layer for initialization, enable/disable and match register configuration of hardware timers.

## Graphic Manager (Details)
The Graphic Manager maintains:
- The map (`map`), copied from `map_o` at reset/start.
- Pill positions and score handling (`UpdateScore`).
- Game state: lives (`NumLife`, `current_lives`), ghost vulnerability (`IsVuln`), win/lose state.
- Power Pill spawn schedule via a randomized time array (`Time_Rand[]`) consumed by `SpawnPower_Pills()`.
- Drawing helpers: `DrawBlock`, `DrawPlayerFull`, `DrawGhost`, `EraseBlock`, etc.

Ghost movement & pathfinding:
- Functions like `SearchPacMan()` and `EscapePacMan()` coordinate chasing or fleeing depending on `IsVuln`.

## Timers
Hardware timers are used to drive cyclic events:
- Timer 0: World/global time tick.
- Timer 1: Pac-Man movement speed.
- Timer 2: Ghost lifecycle (spawn & frightened mode countdown).
- Timer 3: Chase mode interval switching.

`IRQ_timer.c` ISR responsibilities:
- Update player position if input direction is valid.
- Invoke ghost pathfinding or escape routines.
- Decrease counters (e.g. `IsVuln`) and restore normal mode after Power Pill effect.
- Trigger new Power Pill spawn comparing current time with `Time_Rand[index_pills]`.

## Build
Originally designed for the Keil/uVision toolchain (`.uvprojx`, `.uvoptx`). The `Objects/` and `Listings/` directories are build artifacts and should be ignored in version control.

## Suggested Future Improvements
- Refactor power pill handling to eliminate risky index arithmetic and centralize (x,y) coordinate reconstruction.
- Provide a GCC/Makefile build for an open-source toolchain alternative.
- Introduce tests for pure logic (pathfinding, score updates) separated from hardware-dependent code.
- Isolate rendering from game state to enable headless simulation.

## License
This project is licensed under the MIT License. See the `LICENSE` file for the full text.
