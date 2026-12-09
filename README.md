# Othello – Console Board Game in C

A console-based implementation of the classic Othello (Reversi) board game, developed using the C programming language.

## Features

- **Player vs Player:** Play against another human player.
- **Player vs Bot:** Challenge a computer opponent.
- **Two AI Difficulty Levels:**
  - Easy: Selects a random valid move.
  - Hard: Selects the valid move that flips the highest number of opponent's pieces.
- **Two Board Display Modes:** Simple and colorful terminal interfaces.
- **Move Validation:** Checks whether a move follows the rules of Othello.
- **Score Tracking:** Displays both players' scores throughout the game.
- **Interactive Help Menu:** Provides instructions and game rules.

## Technologies Used

- C Programming Language
- Standard C Libraries
- Windows Console API
- ANSI Escape Codes

## How to Play

1. Choose between Player vs Player or Player vs Bot.
2. Select your preferred board style.
3. Enter player names.
4. Place your pieces using row and column coordinates (1–8).
5. Capture your opponent's pieces by surrounding them.
6. The player with the most pieces wins.

## Project Structure

```text
Othello-C/
├── src/
│   └── main.c
├── screenshots/
├── README.md
└── .gitignore
```

## Author

**Mohammadtaha Shariati**

Computer Science Student | C Programmer


## Screenshots

### Main Menu
![Main Menu](screenshots/menu.png)

### Gameplay
![Gameplay](screenshots/gameplay.png)
