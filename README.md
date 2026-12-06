# Pac-Man Game in C

A simple, console-based version of the classic Pac-Man game, made using C programming.

## About the Project

The player controls Pac-Man inside a maze, collects dots, avoids a ghost and tries to collect all the dots without losing all three lives.

This project was made to practise C programming and understand how basic game logic works.

## Features

- Maze made using a 2D array
- Player movement using the keyboard
- Wall collision detection
- Ghost that follows the player
- Three lives
- Score system (10 points per dot)
- Food counter
- Sound effects
- Win and Game Over screens

## Screenshots

### Gameplay
![Gameplay](GameScreenShots/gamePlay.png)

### Title Screen
![Title Screen](GameScreenShots/titleScreen.png)

### Game Over
![Game Over](GameScreenShots/gameOver.png)

## Controls

| Key | Action |
|---|---|
| W | Move Up |
| A | Move Left |
| S | Move Down |
| D | Move Right |
| M | Exit Game |

## Technologies Used

- C Programming Language
- GCC Compiler
- Visual Studio Code
- Windows API
- Windows Multimedia API

## How to Run

**Requirements:** Windows and GCC.

1. Download or clone this repository.
2. Open the `PacMan/src` folder in a terminal.
3. Compile the program:

```bash
gcc pacman.c -o pacman.exe -lwinmm
```

4. Run the game:

```bash
pacman.exe
```

Make sure all four sound files are in the same folder as the executable.

## Project Structure

```text
PacMan/
└── src/
    ├── pacman.c
    ├── ready.wav
    ├── munch.wav
    ├── intermission.wav
    └── death.wav
```

## What I Learned

While working on this project, I got practical experience with:

- 2D arrays
- Functions and loops
- Conditional statements
- Keyboard input
- Coordinate-based movement
- Collision detection
- Basic game logic
- Windows console functions
- Playing sound in C

## Limitations

- Currently works on Windows only.
- Uses one fixed maze and one ghost.
- Ghost movement uses basic chasing logic, not advanced pathfinding.

## Acknowledgements

This project was developed with help from online learning resources and AI tools.

- **GeeksforGeeks:** Used as a learning reference for understanding the basic implementation of a Pac-Man game.
- **ChatGPT:** Used for coding guidance, debugging, understanding concepts and improving parts of the project.

The code was adapted and developed as part of my learning process.

## Author

**AVIRAL ARYAN**

B.Tech – Computer Science and Engineering
