# Astroid Destroyer 🎮

![C Badge](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Platform Badge](https://img.shields.io/badge/Platform-Windows-lightgrey?style=for-the-badge)
![License Badge](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)

> A classic console-based implementation of **Shooter** written in pure C.

---

## About
This is a lightweight command-line game built to demonstrate core C programming concepts and game loop logic. It features a retro ASCII interface and runs directly in your terminal.

## Features
* **Zero Dependencies:** Runs on standard C libraries.
* **Responsive Controls:** Fast input handling for smooth gameplay.
* **Score Tracking:** Keeps track of your current session high score.

---

## Getting Started

### Prerequisites
You need a C compiler installed on your system:
* **Windows:** GCC (MinGW) or Visual Studio.
* **Linux/macOS:** GCC or Clang.

### Installation & Compilation

1.  **Compile the source code:**
    
    *Using GCC (Linux/Windows Git Bash):*
    ```bash
    gcc main.c -o game
    ```

    *Using MSVC (Windows Command Prompt):*
    ```cmd
    cl main.c
    ```

2.  **Run the game:**
3.  
    *Windows:*
    ```cmd
    game.exe
    ```
---

## How to Play

* **Objective:** [Protect the left wall from astroids]
* **Controls:**
    * `W` : Move Up
    * `S` : Move Down
    * `SPACE` : Shoot

---

## Built With
* **C Standard Library** (`stdio.h`, `stdlib.h`)
* **Time Library** (`time.h` for random seed generation)
* **Windows API** (`windows.h` for console manipulation on Windows)
