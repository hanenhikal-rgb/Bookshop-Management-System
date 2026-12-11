
# Bookshop Management System

A C++ and Qt-based Bookshop Management System using OOP and file handling.

A beginner-friendly C++17 desktop application built with Qt 6 Widgets and text-file storage.

## Features
- Login with Admin and Cashier roles
- Book inventory: add, edit, delete, search, and low-stock highlighting
- Customer management
- Sales cart, checkout, stock updates, and receipt generation
- Daily sales total and best-selling ISBN report
- Role-based permissions
- Text-file storage in the `data` folder

## Default Login
- Admin: `admin` / `admin123`
- Cashier: `cashier` / `cashier123`

**Note:** These are demo credentials for educational purposes. Passwords are stored as plain text in this version.

## Requirements
- Qt 6 (Widgets)
- CMake 3.16 or newer
- C++17 compiler

## Build with CMake

Open a terminal in the project folder and run:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the project root so that the `data` and `receipts` folders are found.

## Project Structure
- `src/` — C++ source files
- `include/` — Header files
- `data/` — Application data files
- `docs/` — Project report, manual, and screenshots
- `receipts/` — Generated receipts

## Notes
- The project uses pipe-separated text files. Avoid typing the `|` character inside names or titles.
- Data files are created automatically when needed.
- This is an educational course project.
