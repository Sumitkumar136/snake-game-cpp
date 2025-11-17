# 🐍 Snake Game in C++

A classic **console-based Snake Game** implemented in **C++**, built using **Object-Oriented Programming (OOP)** concepts. This game features smooth controls, difficulty levels, real-time movement using `_kbhit()` and `_getch()`, a growing snake tail, collision detection, and a fully interactive gameplay experience.

---

## 🚀 Features

* **Three Difficulty Levels**: Easy, Medium, Hard
* **Dynamic Snake Movement** (real-time input without pressing Enter)
* **Random Fruit Generation** with no overlap on snake body
* **Snake Tail Growth** on eating fruit
* **Score Tracking**
* **Collision Detection** (walls + self)
* **Clean and Structured OOP Code**
* **Console-based UI** (works on Windows)

---

## 📂 Project Structure

```plaintext
snake-game-cpp/
│
├── main.cpp            # Complete game code
├── README.md           # Project documentation
└── LICENSE             # MIT License
  
```

---

## 🛠️ Technologies Used

* **C++**
* **Windows Console API** (for real-time input)
* **OOP Concepts** (classes, methods, encapsulation)

---

## 🕹️ Controls

| Key   | Action     |
| ----- | ---------- |
| **W** | Move Up    |
| **S** | Move Down  |
| **A** | Move Left  |
| **D** | Move Right |
| **X** | Exit Game  |

---

## 📥 Installation & Run Instructions

### **1. Clone the Repository**

```bash
git clone https://github.com/Sumitkumar136/snake-game-cpp.git
cd snake-game-cpp
```

### **2. Compile the Program** (Windows)

Using **g++**:

```bash
g++ main.cpp -o SnakeGame.exe
```

### **3. Run the Game**

```bash
SnakeGame.exe
```

---

## 📌 Difficulty Levels

* **Easy** → Slow speed
* **Medium** → Balanced (default)
* **Hard** → Fast reaction time required!

---

## 🔧 How It Works (Short Explanation)

* The game uses `_kbhit()` to detect key presses without blocking.
* The snake head moves first, then each tail segment copies the position of the previous one.
* Fruit spawns randomly using `rand()` but never overlaps snake.
* Hitting a wall or tail results in **game over**.

---

## 📜 License

This project is licensed under the **MIT License**. You are free to use, modify, and distribute it.

---

## 🤝 Contributing

Pull requests are welcome! Follow clean commit messages:

```
feat: add new feature
fix: resolve a bug
docs: update documentation
chore: maintenance changes
```

---

## ⭐ Support the Project

If you like this project:

* ⭐ **Star this repository on GitHub**
* 🔁 Share it with others

---

## 👨‍💻 Author

**Sumit Kumar**

---

### Thank you for checking out this project! 🙌
