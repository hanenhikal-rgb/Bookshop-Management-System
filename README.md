# Bookshop Management System

A beginner-friendly C++17 OOP desktop project using Qt 6 Widgets and text files.

## Features
- Login with Admin and Cashier roles
- Book inventory: add, edit, delete, search, low-stock highlighting
- Customer management
- Sales cart, checkout, stock update, and receipt text files
- Daily sales total and best-selling ISBN report
- Text-file storage in the `data` folder

## Default Login
- Admin: `admin` / `admin123`
- Cashier: `cashier` / `cashier123`

Change these demo credentials before real use. Passwords are stored as plain text in this educational version.

## Requirements
- Qt 6 (Widgets)
- CMake 3.16 or newer
- C++17 compiler (Clang is fine)

## Build with CMake
Open a terminal in this project folder:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the project root so that the `data` and `receipts` folders are found.

## Notes
- The project uses pipe-separated text files. Avoid typing the `|` character inside names or titles.
- `data/books.txt`, `data/customers.txt`, `data/sales.txt`, and `data/users.txt` are created automatically.
- Receipts are saved in `receipts/`.
- This is a course-project starter implementation. Review and test the code before submission.
