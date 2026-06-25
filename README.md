#  Snake Game in C

A console-based Snake Game developed in **C** using a **Linked List** data structure. The game allows players to control a snake, collect food, grow in length, and increase their score while avoiding collisions with walls and the snake's own body.

##  Features

* Real-time snake movement using keyboard input
* Snake growth when food is consumed
* Random food generation
* Score tracking
* Collision detection with walls and snake body
* Game Over screen with final score
* Automatic score logging to a text file
* Smooth console rendering with hidden cursor

##  Technologies Used

* C Programming Language
* Windows Console API (`windows.h`)
* Keyboard Input Handling (`conio.h`)
* Dynamic Memory Allocation (`malloc`, `free`)
* File Handling
* Linked Lists

##  Data Structures and Concepts Used

### Singly Linked List

The snake is represented using a linked list where:

* Each node stores the coordinates of a snake segment.
* A new node is added at the head whenever the snake moves.
* The tail node is removed when the snake moves without eating food.
* The snake grows by retaining the tail when food is consumed.

### Other Concepts

* Dynamic Memory Management
* Collision Detection Algorithms
* File Operations
* Random Number Generation
* Console Graphics

##  Controls

| Key | Action     |
| --- | ---------- |
| W   | Move Up    |
| A   | Move Left  |
| S   | Move Down  |
| D   | Move Right |

##  How to Run

### Requirements

* Windows Operating System
* GCC Compiler (MinGW) or any C compiler supporting `windows.h` and `conio.h`

### Compile

```bash
gcc snake.c -o snake
```

### Run

```bash
snake.exe
```

##  Project Structure

```text
Snake-Game/
│
├── snake.c
├── README.md
```

##  Game Rules

1. Control the snake using W, A, S, and D keys.
2. Eat food represented by `@`.
3. Each food item increases your score by 1.
4. Avoid hitting:

   * The walls
   * The snake's own body
5. The game ends upon collision.

##  Score Logging

After every game, the final score and timestamp are automatically saved to:

```text
Snake scores.txt
```

Example:

```text
Score: 12 | on: Thu Jun 25 18:45:10 2026
```

##  Learning Outcomes

Through this project, I gained hands-on experience with:

* Linked List implementation
* Dynamic memory allocation
* File handling in C
* Game logic development
* Collision detection techniques
* Console-based user interfaces

##  Author

**Shanmuka Priya**

* GitHub: https://github.com/ShanmukaPriya9
* LinkedIn: https://www.linkedin.com/in/shanmuka-priya-2372a3373

##  License

This project was developed for academic and learning purposes.
