<div align="center">

# 🐦 Flappy Bird in C++

**A 2D Flappy Bird game built with C++17, SFML 3 and object-oriented design.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![SFML 3](https://img.shields.io/badge/SFML-3-8CC445?style=for-the-badge&logo=sfml&logoColor=white)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)

[Overview](#-project-overview) •
[Features](#-features) •
[Controls](#-controls) •
[OOP Concepts](#-oop-concepts) •
[Build](#-build-and-run) •
[Author](#-author)

---

</div>

## 📌 Project Overview

This is a 3rd semester university project at Superior University, Lahore, for Object-Oriented Programming, supervised by **Sir Hafiz Ahmed**. The player keeps a bird in the air, flies it through the gaps between pipes and scores one point for each pipe pair passed.

![Gameplay](flappy_bird_ss.png)

## ✨ Features

- Start menu with a START button
- Gravity and jump physics based on delta time
- Pipes with random gap positions
- Scrolling ground
- Collision detection with pipes, ground and the top of the screen
- Score counter and a high score saved to a file
- Error handling for a missing or damaged high score file
- Background music and sound effects for start and game over
- Restart after game over

## 🎮 Controls

| Action | Input |
| :--- | :--- |
| Start the game | `Enter` or left click on START |
| Flap | `Space` |
| Restart after game over | `R` |

## 🧠 OOP Concepts

| Concept | Where it is used |
| :--- | :--- |
| Abstraction | `GameObject` and `Collidable` declare pure virtual functions |
| Inheritance | `Bird`, `Pipe` and `Ground` derive from `GameObject` |
| Multiple inheritance | The same three classes also implement `Collidable` |
| Polymorphism | `check_collision` calls `get_bounds()` through `Collidable` references |
| Encapsulation | `ScoreManager` and `HighScore` keep their data private |
| Composition | `Game` owns the bird, ground, pipes and score objects |
| Static member | `Pipe::pipe_count` counts live pipes |
| Exception handling | `FileError` derives from `std::runtime_error` |
| Smart pointers | `std::unique_ptr` manages game object memory |

## 🧩 Class Diagram

```mermaid
classDiagram
    GameObject <|-- Bird
    GameObject <|-- Pipe
    GameObject <|-- Ground
    Collidable <|.. Bird
    Collidable <|.. Pipe
    Collidable <|.. Ground
    Game *-- Bird
    Game *-- Ground
    Game *-- PipeManager
    Game *-- ScoreManager
    Game *-- HighScore
    PipeManager *-- Pipe
```

## 📂 Project Structure

```text
core/object/
├── main.cpp              Entry point
├── Game.h / .cpp         Game loop, input, states, rendering
├── GameObject.h / .cpp   Abstract base class
├── Bird.h / .cpp         Bird movement and physics
├── Pipe.h / .cpp         One top and bottom pipe pair
├── PipeManager.h / .cpp  Spawns and removes pipes
├── Ground.h / .cpp       Scrolling ground
├── Collidable.h          Collision interface
├── Collision.h / .cpp    Collision between two objects
├── Rect.h / .cpp         Rectangle overlap test
├── ScoreManager.h / .cpp Current score
├── HighScore.h / .cpp    High score file handling
└── Config.h              Screen size constants
```

## 🚀 Build and Run

You need Windows and [MSYS2](https://www.msys2.org/). The game loads `C:/Windows/Fonts/arial.ttf`.

1. In the MSYS2 UCRT64 terminal, install the compiler and SFML:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
```

2. Add `C:\msys64\ucrt64\bin` to your Windows `PATH`.

3. In PowerShell, clone, compile and run:

```git clone https://github.com/husnianmahmood/flappy-bird-cpp.git
cd flappy-bird-cpp/core/object
g++ -std=c++17 *.cpp -o flappy.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
.\flappy.exe
```

## 👤 Author

**Husnain Mahmood**, BS Software Engineering, Superior University, Lahore

[![GitHub](https://img.shields.io/badge/GitHub-husnianmahmood-181717?style=flat&logo=github)](https://github.com/husnianmahmood)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-husnainmahmood--se-0A66C2?style=flat)](https://linkedin.com/in/husnainmahmood-se)

**Instructor:** Sir Hafiz Ahmed

## 📄 License

This project is licensed under the [MIT License](LICENSE).
