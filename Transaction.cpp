#include <string>
#include <iostream>
#include "Transaction.h"
using namespace std;


Transaction::Transaction(int pid, string bt, string act, Date when) 
: patronId(pid), bookTitle(bt), action(act), date(when) {}


int Transaction::getPatronId() const {
    return patronId;
}

std::string Transaction::getBookTitle() const {
    return bookTitle;
}

std::string Transaction::getAction() const {
    return action;
}

string Transaction::getDate() const {
    return date.toISO();
}

Transaction Transaction::checkout(int pid, const std::string& title, Date when, Date due) {
    Transaction t(pid, title, "CHECKOUT", when);
    t.dueDate = due;
    t.hasDueDate = true;
    return t;
}
Transaction Transaction::returnBook(int pid, const std::string& title, Date when) {
    return Transaction(pid, title, "RETURN", when);
}

string Transaction::toLogLine() const {
    std::ostringstream oss;
    oss << date.toISO() << ","
        << patronId << ","
        << action << ","
        << bookTitle;
    if (hasDueDate) oss << ",DUE:" << dueDate.toISO();
    return oss.str();
}

void Transaction::displayTransaction() const {
    std::cout << "[" << date.toISO() << "] "
                << "Patron " << patronId << " "
                << action << " \"" << bookTitle << "\"";
    if (hasDueDate) std::cout << " (Due " << dueDate.toISO() << ")";
    std::cout << "\n";
}