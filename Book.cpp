#include <string>
#include "Book.h"
using namespace std;

Book::Book(string t, string a, Genre g) 
: title(t), author(a), genre(g) {}

void Book::setStatus(BookStatus s) {
   status = s;
}

BookStatus Book::getStatus() const {
    return status;
}


const string& Book::getTitle() const {
    return title;
}

const string& Book::getAuthor() const {
    return author;
}

Genre Book::getGenre() const {
    return genre;
}

void Book::displayInfo() const {
    cout << *this << endl;
}

bool Book::operator==(const Book& other) const {
    return title == other.title && author == other.author;
}

std::ostream& operator<<(std::ostream& os, const Book& b) {
    cout << "[" << b.getType() << "]" << endl;
    os << "Title: " << b.title << endl;
    os << "Author: " << b.author << endl;
    os << "Genre: " << toString(b.genre) << endl;

    std::string extra = b.extraField();
        if (!extra.empty()) {
            os << extra;
        }

    return os;
}
