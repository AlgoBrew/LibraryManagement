#include <string>
#include <sstream>
#include "EBook.h"
using namespace std;

EBook::EBook(string t, string a, Genre g, double size)
: Book(t, a, g), fileSizeMB(size) {}

void EBook::displayInfo() const {
    cout << *this << endl;
}

string EBook::getType() const{
    return "EBook";
}

string EBook::extraField() const {
    std::ostringstream oss;
    oss << "FileSizeMB: " << fileSizeMB;
    return oss.str();   
}

string EBook::getExtra() const {
    std::ostringstream oss;
    oss << fileSizeMB;
    return oss.str();     
}

double EBook::getFileSizeMB() const {
    return fileSizeMB;
}

