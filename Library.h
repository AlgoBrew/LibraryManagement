#pragma once
#include <vector>
#include <map>
#include <string>
#include <memory>
#include "Book.h"
#include "EBook.h"
#include "PrintedBook.h"
#include "Patron.h"
#include "Transaction.h"
#include "FileUtils.h"

class Library {
private:
    std::vector<std::unique_ptr<Book>> booksOwned;

    // Fast lookups
    std::map<std::string, Book*> titleIndex; // title -> Book*
    std::map<int, Patron> patronsById;       // id -> Patron
    std::vector<Transaction> transactions;

    static std::string trim(std::string s);
    Book* findBookByTitleOrThrow(const std::string& title) const;
    Patron& findPatronOrThrow(int id);

public:
    // Load tada
    void loadData(const std::string& booksFile = "books.txt",
                  const std::string& patronsFile = "patrons.txt");

    // Save data
    void saveData(const std::string& booksFile = "books.txt",
                const std::string& patronsFile = "patrons.txt",
                const std::string& transactionsFile = "transactions.txt") const;

    // Add a book 
    void addBook(std::unique_ptr<Book> b);

    void addPatron(const Patron& p);

    void checkoutBook(int patronId, const std::string& title, int loanDays = 14);

    void returnBook(int patronId, const std::string& title);

    void displayBooks() const;

    void displayPatrons() const;

    void displayTransactions() const;

    void searchByAuthor(const std::string& authorQuery) const;

    void searchByGenre(Genre g) const;
};


