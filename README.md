# DSA Visualizer

An interactive desktop app that shows how data structures and algorithms work, step by step. Built as a 3rd semester project in C++ with SFML.

## Purpose
Data structures are easier to understand when you can watch them change. This app animates each operation and explains what is happening at every step.

## Demo
<!-- Delete this line and drag your MP4 video here -->

## Modules
| Module | What you can do | Limit |
|---|---|---|
| Array | Insert and delete at the beginning or end | 5 starting values |
| Stack | Push, pop and peek, with overflow and underflow messages | 5 items |
| Queue (linked list) | Enqueue and dequeue | 5 nodes |
| Singly Linked List | Insert and delete at a position | 15 nodes |
| Circular Doubly Linked List | Insert and delete at a position, with `next` and `prev` links | 15 nodes |
| Fibonacci | Follow the recursion tree | n from 0 to 7 |
| Linear Search | Find every occurrence of a value | 20 elements |
| Binary Search | Track `low`, `mid` and `high` on a sorted array | 20 elements |
| Bubble Sort | Watch comparisons and swaps | 20 elements |
| Quick Sort | Watch pivot placement and pointers | 20 elements |

## Controls
Choose a module from the home screen with the mouse, and use **Back** to return. Each screen shows its own instructions. In step-by-step modules, press **SPACE** to move to the next step.

## Technology Stack
- **Language:** C++17
- **Graphics library:** SFML 3
- **Platform:** Windows

## Clone the Repository
```bash
git clone https://github.com/YOUR-USERNAME/DSA-Visualizer.git
cd DSA-Visualizer
```
No Git? Click **Code** > **Download ZIP** on the repository page and unzip it.

## Build and Run

### Option 1: MSYS2 (UCRT64 terminal)
```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
g++ -std=c++17 *.cpp -o DSAVisualizer -lsfml-graphics -lsfml-window -lsfml-system
./DSAVisualizer
```

### Option 2: Visual Studio
1. Download SFML 3 from https://www.sfml-dev.org/download/ (match your compiler).
2. Create an empty C++ project and add all the `.cpp` files.
3. Set the language standard to C++17 or newer.
4. Add SFML's `include` and `lib` folders, and link the graphics, window and system libraries.
5. Copy the SFML DLLs next to the `.exe`, then run.

The app uses the Poetsen One font if it finds `PoetsenOne-Regular.ttf`, and Arial otherwise.

## Project Structure
```
main.cpp                      Home screen and menu
ArrayVisualizer.cpp
Stack.cpp
Queue.cpp
SinglyLinkedList.cpp
CircularDoublyLinkedList.cpp
Fibonacci.cpp
LinearSearch.cpp
BinarySearch.cpp
BubbleSort.cpp
QuickSort.cpp
```

## Contributors
- **Your Name** ([@YOUR-USERNAME](https://github.com/YOUR-USERNAME))
- **Teammate Name**
