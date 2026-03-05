# Library Management System (C++)

## Overview

This project implements a **console-based Library Management System** written in **C++ (C++17)**.  
The program simulates the basic operations of a real-world library, allowing users to manage books, patrons, and borrowing transactions through a menu-driven interface.

The system supports two types of books: **PrintedBook** and **EBook**, both derived from a common **Book** base class. This design demonstrates **object-oriented programming principles**, particularly **inheritance and polymorphism**, allowing different book types to share common attributes (title, author, genre, and status) while storing their own specific information such as page count or file size.

The core controller of the system is the **Library** class, which manages all library data structures and operations. It stores books using `std::vector<std::unique_ptr<Book>>` to ensure proper memory management through **RAII**, while a `std::map<std::string, Book*>` index provides fast lookup of books by title. Patrons are managed using a `std::map<int, Patron>`, allowing efficient access by patron ID.

The program supports the following major operations:

- Loading book and patron data from text files at startup
- Displaying books and patrons stored in the system
- Checking out books to patrons with automatic due date calculation
- Returning books and updating their availability status
- Searching books by **author** or **genre**
- Recording all checkout and return activities as **transactions**
- Saving updated data back to files when the program exits

Transactions are recorded using the **Transaction** class, which stores details such as the patron ID, book title, transaction type, and date. The **Date** class is responsible for generating the current date and calculating due dates.

To improve code reuse and modularity, file input/output operations are implemented using **template utility functions** (`saveToFile` and `loadFromFile`) defined in `FileUtils.h`. These functions encapsulate file opening, error handling, and stream management while allowing custom read/write logic to be passed as lambda expressions.

Overall, this project demonstrates practical use of several important C++ programming concepts, including:

- Object-oriented design with inheritance and polymorphism
- Smart pointers (`std::unique_ptr`) for safe memory management
- Standard Template Library containers (`vector`, `map`)
- File input and output
- Exception handling
- Template programming
- Menu-driven user interfaces

The system structure is modular and extensible, allowing additional features—such as new book types, improved search capabilities, or database integration—to be added with minimal modification to the existing code.

---

# Class Structure

## 1. Book (Base Class)

**Files**

Book.h  
Book.cpp  

The `Book` class is the **base class** for all book types.

### Responsibilities

Stores common book information:

- Title
- Author
- Genre
- Book status (Available / CheckedOut)

### Key Functions

- `getTitle()`
- `getAuthor()`
- `getGenre()`
- `getStatus()`
- `setStatus()`
- `displayInfo()`
- `getType()` (virtual)
- `getExtra()` (virtual)

Derived classes override virtual functions to provide specific information.

---

## 2. PrintedBook (Derived Class)

**Files**

PrintedBook.h  
PrintedBook.cpp  

Represents a **physical book**.

### Additional Data

- `pageCount`

### Key Function

`getExtra()` returns the number of pages.

Example:

PrintedBook  
Title: The Great Gatsby  
Pages: 180  

---

## 3. EBook (Derived Class)

**Files**

EBook.h  
EBook.cpp  

Represents a **digital book**.

### Additional Data

- `fileSizeMB`

### Key Function

`getExtra()` returns the file size.

Example:

EBook  
Title: Quantum Physics 101  
File Size: 4.5 MB  

---

## 4. Patron

**Files**

Patron.h  
Patron.cpp  

Represents a **library user**.

### Data Stored

- Patron ID
- Patron name
- List of borrowed books

### Responsibilities

- Borrow books
- Return books
- Display patron information

---

## 5. Transaction

**Files**

Transaction.h  
Transaction.cpp  

Represents a **checkout or return operation**.

### Data Stored

- Patron ID
- Book title
- Transaction type
- Date
- Due date (for checkout)

### Key Functions

- `checkout()`
- `returnBook()`
- `toLogLine()`
- `displayTransaction()`

Transactions can be saved to a **transaction log file**.

---

## 6. Date

**Files**

Date.h  
Date.cpp  

Handles **date operations** for transactions.

### Features

- Current date retrieval
- Date formatting
- Adding loan days
- Generating due dates

Example:

Checkout date: 2026-03-04  
Due date:      2026-03-18  

---

## 7. Library

**Files**

Library.h  
Library.cpp  

The `Library` class is the **core controller of the system**.

### Responsibilities

Manages all data structures:

- `vector<unique_ptr<Book>> booksOwned`
- `map<string, Book*> titleIndex`
- `map<int, Patron> patronsById`
- `vector<Transaction> transactions`

### Main Operations

- Load data from files
- Save data to files
- Checkout books
- Return books
- Search books by author
- Search books by genre
- Display books, patrons, and transactions

---

## 8. FileUtils (Template Utilities)

**File**

FileUtils.h  

Provides **template functions for file operations**.

Examples:

- `saveToFile(...)`
- `loadFromFile(...)`

These functions allow reusable file reading and writing logic using templates.

---

## 9. Main Program

**File**

Main.cpp  

Contains the **menu-driven interface** for interacting with the system.

### Typical Menu Options

- Display books
- Display patrons
- Display transactions
- Checkout a book
- Return a book
- Search by author
- Search by genre
- Save data
- Exit program

---

# Data Files

The program reads and writes the following files:

- Books.txt
- Patrons.txt
- transactions.txt

---

## Books.txt format

Genre,Title,Author,Type,Extra

Example:

Fiction,The Hobbit,J.R.R. Tolkien,EBook,2.1  
Fiction,The Great Gatsby,F. Scott Fitzgerald,PrintedBook,180  

---

## Patrons.txt format

ID,Name

Example:

1,Jane Doe  
2,John Smith  

---

## transactions.txt format

Transaction log file storing checkout and return events.

Example:

CHECKOUT,1,The Hobbit,2026-03-04,2026-03-18  
RETURN,1,The Hobbit,2026-03-10  

---

# Compilation

Compile the program using a C++17 compiler.

Example (MinGW / g++):

g++ -std=c++17 *.cpp -o main.exe

Run the program:

main.exe

---

# Concepts Demonstrated

This project demonstrates the following C++ programming concepts:

- Object-Oriented Programming
- Inheritance and polymorphism
- Smart pointers (`std::unique_ptr`)
- STL containers (`vector`, `map`)
- File input/output
- Exception handling
- Template functions
- Menu-driven program design