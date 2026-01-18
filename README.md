# 🖥️ Custom C++ Interpreter

A custom programming language interpreter built from scratch in C++. This project implements a complete language pipeline including a **Lexer**, **Recursive Descent Parser**, **AST (Abstract Syntax Tree)** generation, and a **Tree-Walk Interpreter**.

The language supports dynamic arrays, custom structures, recursion, and pattern matching.

## ✨ Language Features

* **Data Types:** Integers (`Z`), Reals (`R`), Strings (`str`), Arrays, and Structs.
* **Control Flow:** `if/else`, `while` loops, and `match` (pattern matching).
* **Functions:** Recursive function support with local scope.
* **Data Structures:**
    * **Arrays:** Dynamic arrays with methods like `.push()`, `.pop()`, `.len()`.
    * **Structs:** User-defined data structures.
* **Syntax:** Custom syntax using `start ... end` blocks and `!` as a statement terminator.

## 🛠️ Architecture

1.  **Lexer (`Lexer.cpp`):** Tokenizes the source code, handling comments (`/\ ... \/`) and various literals.
2.  **Parser (`Parser.cpp`):** A recursive descent parser that constructs an Abstract Syntax Tree (AST) from the tokens.
3.  **Interpreter (`Interpreter.cpp`):** Traverses the AST recursively, managing environments (scopes) and executing logic.

## 🚀 Getting Started

### Prerequisites
* C++ Compiler (GCC or Clang)

### Compilation
Since the project consists of multiple source files, compile them together:

```bash
g++ main.cpp Lexer.cpp Parser.cpp Interpreter.cpp -o interpreter