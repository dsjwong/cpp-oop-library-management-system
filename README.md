# Library Management System (C++ OOP)

A full-featured library management system built in C++ with object-oriented design. Manages books, users, borrowing/returning, waitlists, and revenue tracking across multiple interconnected classes.

## Overview

Models a real library's core operations: adding books and users, borrowing and returning books (with fine calculation), waitlist management when books are unavailable, and revenue reporting. The system is tested via stdin-driven test cases covering the full class hierarchy.

## Tech Stack

- **Language:** C++17
- **Concepts:** OOP, linked lists, pointers, dynamic memory, multi-class architecture
- **Build:** Makefile

## Key Concepts

- `Book`: ID, title, author, rental fee, availability, borrower tracking
- `BookList`: linked-list container for books with add, search, remove operations
- `User`: ID, name, currently borrowed books, borrow/return interface
- `Library`: top-level manager — users, book catalogue, borrow/return logic, revenue, waitlists

## Project Structure

```
cpp-oop-library-management-system/
├── main.cpp         # Test driver with multiple test cases
├── Book.h / Book.cpp
├── BookList.h / BookList.cpp
├── User.h / User.cpp
├── Library.h / Library.cpp
└── makefile
```

## How to Build & Run

```bash
make
echo "1" | ./main    # Add users, print details
echo "2" | ./main    # Add books, check revenue
echo "3" | ./main    # Borrow a book
# ...
```

## Test Case Coverage

- Adding and retrieving users by ID
- Adding books and computing total revenue
- Borrowing books (availability check, fee deduction)
- Returning books (fine calculation for overdue returns)
- Waitlist: queue users when a book is unavailable
- Removing books and users from the library
- Edge cases: borrowing already-borrowed books, returning non-borrowed books

## Building

Requires a C++17-compatible compiler (GCC 9+ or Clang 10+).

```bash
# Compile
g++ -std=c++17 -O2 -Wall -o main main.cpp

# Or with CMake (if CMakeLists.txt is present)
cmake -B build && cmake --build build
```

No external libraries required — standard library only.
