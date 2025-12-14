# Console Calculator in C++

## Description

A simple console calculator developed in C++ as part of an individual university project for the first term. 
The program performs basic arithmetic operations and demonstrates fundamental C++ programming principles.

## Development

This project was developed using:
- Programming Language: C++
- Development Environment: CLion
- Build System: CMake

## Features
1. Standard Calculator Mode
- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*`)
- Division (`/`)
- Exponentiation (`^`)
- Parentheses support
- Floating-point numbers
- Unary minus
- Interactive console interface

## Requirements

- C++ compiler with C++11 support or higher
- CMake version 3.20 or higher
- CLion IDE (recommended) or other development environment

## Installation and Build

### Building with CMake

```bash
# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build .
```

### Building in CLion

1. Open the project in CLion
2. Ensure CLion is configured for CMake
3. Click "Build" or use Ctrl+F9 shortcut

## Usage

After building, run the executable:

```bash
./Calculator
```

The program starts in interactive mode and displays the full main menu:

```
==============================
        Calculator Menu
==============================
1. Standard Calculator Mode
0. Exit
------------------------------
Select an option:
```

### Menu Options

#### 1. StandardCalculator mode

After selecting this mode, the calculator switches to expression evaluation:

```
--- Standard Calculator Mode---
Enter arithmetic expression. You can use: +, -, *, /, ^, (, ). (empty line to return to menu)
> 
```

Example session:

```
> 2 ^ 3
8

> (2 + 3) ^ 2
25
```

#### 2. Exit

Terminates the program.


### Detailed Description of Command-Line Arguments

The program processes command-line arguments at startup and selects the execution mode based on the first argument.

- If the first argument is `--help`, the program prints a short usage guide and exits immediately without performing any calculations.
  This option is intended for quick reference and does not require any additional arguments.

  Example:
  ```bash
  ./Calculator --help
  ```

  Output:
  ```
  Calculator usage:
    --help                Show this help message
    --standard            Run standard calculator mode
    --expr "expression"   Calculate expression and exit
  ```

- If the first argument is `--standard`, the program starts directly in **Standard Calculator Mode**, skipping the main menu.
  In this mode, the user can interactively enter arithmetic expressions until choosing to return to the menu or exit the program.

  Example:
  ```bash
  ./Calculator --standard
  ```

- If the first argument is `--expr`, the program expects the second argument to be a string containing an arithmetic expression.
  The expression is parsed, validated, evaluated, and the result is printed to standard output.
  After that, the program terminates.

  Example:
  ```bash
  ./Calculator --expr "(2 + 3) ^ 2 - 4 / 2"
  ```
  
  Output:
  ```
  23
  ```
