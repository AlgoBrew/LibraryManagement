#include <string>
#include "PrintedBook.h"
using namespace std;


PrintedBook::PrintedBook(string t, string a, Genre g, int pages)
: Book(t, a, g), pageCount(pages) {}

void PrintedBook::displayInfo() const {
    cout << *this << endl;
}

string PrintedBook::getType() const {
    return "PrintedBook";
}

string PrintedBook::extraField() const {
    return "Pages: " + to_string(pageCount);
}

string PrintedBook::getExtra() const {
    return to_string(pageCount);
}

int PrintedBook::getPageCount() const {
    return pageCount;
}

