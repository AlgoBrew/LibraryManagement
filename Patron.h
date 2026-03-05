#pragma once
#include <string>
#include <vector>
#include "Book.h"

class Patron {
private:
    std::string name;
    int id;
    std::vector<Book*> borrowedBooks;
public:
    Patron(int i, std::string n);
    void borrowBook(Book* b);
    void returnBook(Book * b);
    void displayPatron() const;

    const std::string& getName() const;
    int getId() const;

    bool operator==(const Patron& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Patron& p);

    bool hasBorrowedTitle(const std::string& title) const;

};