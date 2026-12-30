# Library Booking System

A console library program written in C++ for our first-year programming course.

It keeps a small catalogue of library items, lets a student book a copy and return it later, and keeps track of who has what. The catalogue is built with a `LibraryItem` base class and two derived classes, `Book` and `ReferenceBook`. Reference books still show up in the list, but the program refuses to book them because they are not allowed out of the library.

## How to compile and run

You need a C++ compiler (g++ from MinGW-w64 on Windows, or the g++ that comes with your Linux/macOS machine).

**Windows (Command Prompt or PowerShell):**

```
g++ -std=c++17 -Wall -Wextra library.cpp -o library.exe
library.exe
```

**Linux / macOS:**

```
g++ -std=c++17 -Wall -Wextra library.cpp -o library
./library
```

The program compiles with no warnings. It runs in the terminal and waits for a number from the menu.

## Features

- Show the whole catalogue, sorted by title
- Search for an item by typing a word from the title
- Book an item by its ID and record it under the student's name
- Return an item and put the copy back
- Show all active bookings
- Reference books are listed but can never be booked
- A copy count per item, so the program says no when every copy is out

## Menu

```
1. Show all items (sorted by title)
2. Search for an item
3. Book an item
4. Return an item
5. Show my bookings
0. Exit
```

## Notes

This was a course project made by a team of three. We tested the program with more than 30 cases (wrong IDs, booking a reference book, booking the last copy, returning something that was never booked) and fixed 10 bugs before submitting it.
