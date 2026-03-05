#pragma once
#include <ctime>
#include <string>
#include "Date.h"

class Transaction {
private:
    int patronId;
    std::string bookTitle;
    //std::string date;
    std::string action; // "CHECKOUT" or "RETURN"
    Date date;
    Date dueDate;
    bool hasDueDate{false};

public:
    Transaction(int pid, std::string bt, std::string act, Date when);

    int getPatronId() const;
    std::string getBookTitle() const;
    std::string getAction() const;
    std::string getDate() const;

    static Transaction checkout(int pid, const std::string& title, Date when, Date due);
    static Transaction returnBook(int pid, const std::string& title, Date when);

    std::string toLogLine() const;
    void displayTransaction() const;


};   
