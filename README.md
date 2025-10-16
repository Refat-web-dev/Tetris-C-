# 🎮 BrickGame: Tetris

A classic **Tetris** implementation in **C (C11)** using the **ncurses** library.  
The project follows a **structured programming** approach and uses a **finite state machine** for the game logic.  
Runs directly in the Linux terminal.

---

## ✨ Features
- Piece rotation ⬅️➡️🔄  
- Horizontal movement  
- Hard drop (instant fall)  
- Next piece preview  
- Line clearing with score calculation  
- High score saving between sessions  
- Level system (up to 10) with increasing speed  
- Game Over detection at the top of the board  
- Unit tests with **Check** framework (80%+ coverage)  

---

## 📸 Screenshots

Gameplay:

![Tetris gameplay](misc/screenshots/gameplay1.png)
![Tetris gameplay](misc/screenshots/pause.png)

Game Over screen:

![Game Over](misc/screenshots/gameover.png)

---

## 📂 Project Structure
```

├── src/ 
│   ├── brick_game/tetris   # Core game logic 
│   └── gui/cli             # Terminal interface (ncurses) 
├── tests/                  # Unit tests (Check) 
├── misc/<br>
│   └── screenshots/        # Screenshots 
├── Makefile                # Build system 
└── README.md               # Documentation

````

---

## ⚙️ Dependencies

### Ubuntu / Kubuntu
```bash
sudo apt update
sudo apt install -y build-essential pkg-config \
    libncurses-dev check lcov gcovr clang-format \
    gdb valgrind cppcheck doxygen
````

### Fedora

```bash
sudo dnf install -y gcc make pkgconfig ncurses-devel check-devel \
    lcov gcovr clang-tools-extra gdb valgrind cppcheck doxygen
```

### Arch / Manjaro

```bash
sudo pacman -Syu --needed base-devel gcc make pkgconf ncurses \
    check lcov gcovr clang gdb valgrind cppcheck doxygen
```

---

## 🚀 Build & Run

```bash
# Clone the repository
git clone https://github.com/username/brickgame-tetris.git
cd brickgame-tetris

# Build the project
make all

# Run the game
./tetris
```

---

## 🧪 Tests & Coverage

Run unit tests:

```bash
make test
```

Generate coverage report:

```bash
make gcov_report
```

The HTML report will be available in the `report/` directory.

---

## 📜 License

This project is licensed under the **MIT License**.
Feel free to use, modify, and share 🎉

