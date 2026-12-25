# 🎨 Color Guessing Game (C++)

A console game where you guess the color picked by the computer before time runs out.

## Features

- Three difficulty levels: Easy (5 colors), Medium (10), Hard (15)
- 25-second live timer for each guess
- 5 wrong or invalid attempts allowed per game
- A new random color for every guess
- Score and high score for the current session
- Input validation with exception handling

## How to run

This game is for **Windows**, because it uses `<conio.h>`. You need a compiler such as MinGW g++.

```bash
git clone https://github.com/kashifedu069-star/Color-Guessing-Game.git
cd Color-Guessing-Game
g++ ColorGuessingGame.cpp -o game
game.exe
```

## How to play

1. Enter your name and choose **Start Game**.
2. Select a difficulty level.
3. Type a color from the list in lowercase and press **Enter**.
4. Each correct guess adds 1 point. The game ends after 5 misses or when time runs out.

## Concepts used

Functions, arrays, loops, random numbers, time handling, keyboard input and exception handling.
