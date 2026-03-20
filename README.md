# ATM Simulation System

A fully functional ATM simulator built in C++ using the SFML graphics library.

## Features

- Account creation and secure login
- Password protection with lockout after 3 failed attempts (60 second cooldown)
- Deposit and withdrawal with input validation
- Maximum withdrawal limit of $20,000 per transaction
- Last 5 transactions history
- Account deletion
- Clean GUI built entirely with SFML primitives

## Tech Stack

- **Language:** C++
- **Graphics:** SFML 3.x
- **Data:** In-memory (vector-based account storage)
- **IDE:** Visual Studio / VS Code

## Project Structure
```
ATM/
├── main.cpp        — GUI, event handling, screen state machine
├── Account.h       — Account struct definition
├── Account.cpp     — Account storage and lookup logic
└── consola.ttf     — Font file (Consolas)
```

## How to Run

### Prerequisites
- SFML 3.x installed
- C++17 compiler (g++ or MSVC)

### Compile with g++
```bash
g++ main.cpp Account.cpp -o atm -lsfml-graphics -lsfml-window -lsfml-system
./atm
```

### Compile with MSVC
Link against SFML libraries in your project settings.

> Make sure `consola.ttf` is in the same directory as the executable.

## Screenshots

*Coming soon*

## Author

**Ibrahim Talib**  
CS Student @ LUMS — Cybersecurity Specialization  
[Portfolio](https://ibrahim-talib.github.io) · [GitHub](https://github.com/Ibrahim-Talib)