Library Management System (C++)

A console-based Library Management System built in C++, designed to efficiently manage books, members, and borrowing records using object-oriented programming and file handling.

Overview

This project allows librarians to add books and members, issue and return books, search by title or author, and view all borrowing records — with all data persistently stored in local files.

Features


Add Book — Add books with title, author, and genre; auto-generates Book ID
Display All Books — View all books with availability status in a formatted table
Search Books — Search by title or author (case-insensitive partial match)
Add Member — Register new library members with auto-generated Member ID
Display Members — View all registered members
Issue Book — Issue an available book to a member with validation
Return Book — Mark a book as returned and update availability
Borrowing Records — View all issue/return history with status
Persistent Storage — All data saved across sessions via file handling


Tech Stack


Language: C++ (C++11)
Concepts Used: Object-Oriented Programming (Classes, Encapsulation), File Handling (fstream), STL (vector, algorithm), Templates, Lambda Functions


How to Compile & Run

bashg++ -std=c++11 LibraryManagementSystem.cpp -o lms
./lms

On Windows:

bashlms.exe

File Structure

├── LibraryManagementSystem.cpp   # Main source code
├── books.dat                     # Stores book records
├── members.dat                   # Stores member records
├── borrowings.dat                # Stores issue/return history
└── README.md                     # Project documentation

Sample Menu

╔══════════════════════════════╗
║   LIBRARY MANAGEMENT SYSTEM   ║
╠══════════════════════════════╣
║  1. Add Book                  ║
║  2. Display All Books         ║
║  3. Search Books              ║
║  4. Add Member                ║
║  5. Display All Members       ║
║  6. Issue Book                ║
║  7. Return Book               ║
║  8. View Borrowing Records    ║
║  0. Exit                      ║
╚══════════════════════════════╝

Expected Outcome

A functional application that enables book addition, issue and return processing, and search by title or author for streamlined library operations.

Author

Developed as part of the Thiranex Internship Program.
