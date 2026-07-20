# File-Based Dynamic Student Database System in C

A lightweight, high-performance Command-Line Interface (CLI) application built in ANSI C to manage student records. The system utilizes dynamic memory allocation for real-time record scaling and direct binary file I/O operations for persistent storage.

---

## 📸 Overview

This system allows users to create, store, display, and persist student records between program execution cycles without hardcoded storage constraints.

---

## 🔑 Key Features

- **Dynamic Memory Allocation**: Uses `malloc()` and `realloc()` to automatically expand storage capacity at runtime as records grow.
- **Binary Data Persistence**: Directly writes and reads binary representation of standard structures using `fwrite()` and `fread()`, eliminating custom serialization overhead.
- **Buffer Safety & Input Handling**: Implements clean buffer clearing routines and safe string reads using `fgets()` and `strcspn()` to prevent string overflow.
- **Zero External Dependencies**: Built strictly using the C Standard Library (`stdio.h`, `stdlib.h`, `string.h`).

---

## 🛠️ Technical Concepts Demonstrated

| Concept | Implementation Details |
| :--- | :--- |
| **Structures (`struct`)** | Custom data types combining integer roll numbers, fixed-length strings, and floating-point GPAs. |
| **Dynamic Memory** | Dynamic expansion strategy (doubling array capacity when full) using memory allocation functions. |
| **Pointers & Heap Management** | Safe explicit heap memory allocation, re-allocation checking, and cleanup via `free()`. |
| **File I/O Streams** | Standard C File Streams operating in binary modes (`rb` / `wb`) with explicit error handling. |

---

## 🖥️ Getting Started

### Prerequisites
A modern C compiler such as `gcc` or `clang`.

### Compilation

Compile the code using standard C parameters with warnings enabled:

```bash
gcc -Wall -Wextra -std=c99 main.c -o student_db
