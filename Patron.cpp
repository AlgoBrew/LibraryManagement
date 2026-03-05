
#include <iostream>
#include <algorithm>
#include "Patron.h"
using namespace std;

Patron::Patron(int i, string n) : id(i), name(n) {}

const std::string& Patron::getName() const {
    return name;
}

int Patron::getId() const {
    return id;
}

// Borrow a book
void Patron::borrowBook(Book* b) {
    if (!b) {
        throw std::invalid_argument("Null book pointer.");
    }
    borrowedBooks.push_back(b);
}

// Return a book
void Patron::returnBook(Book * b) {
    if (!b) {
        throw std::invalid_argument("Null book pointer.");
    }
    auto it = std::find(borrowedBooks.begin(), borrowedBooks.end(), b);
    if (it == borrowedBooks.end()) {
        throw std::runtime_error("This patron did not borrow that book.");
    }
        
    borrowedBooks.erase(it);
}


void Patron::displayPatron() const {
    std::cout << *this << "\n";
    if (borrowedBooks.empty()) {
        std::cout << "  Borrowed: (none)\n";
    } 
    else {
        std::cout << "  Borrowed:\n";
        for (const auto* b : borrowedBooks) {
            if (b) {
                std::cout << "    - " << b->getTitle() << "\n";
            }
        }
    }   
}

bool Patron::hasBorrowedTitle(const std::string& title) const {
return std::any_of(borrowedBooks.begin(), borrowedBooks.end(),
    [&](Book* bp){ return bp && bp->getTitle() == title; });
}



bool Patron::operator==(const Patron& other) const {
    return id == other.id;
}
std::ostream& operator<<(std::ostream& os, const Patron& p) {
    os << "Patron(ID=" << p.id << ", Name=\"" << p.name << "\")";
    return os;
}
