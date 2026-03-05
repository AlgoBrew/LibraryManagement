#include <fstream>
#include "Library.h"
#include "FileUtils.h"

// Remove space in the font or back of a string
std::string Library::trim(std::string s) {
    auto isSpace = [](unsigned char c){ return std::isspace(c); };
    while (!s.empty() && isSpace((unsigned char)s.front())) s.erase(s.begin());
    while (!s.empty() && (isSpace((unsigned char)s.back()) || s.back() == '\r')) s.pop_back();
    return s;
}

// Find book
Book* Library::findBookByTitleOrThrow(const std::string& title) const {
    auto it = titleIndex.find(title);
    if (it == titleIndex.end() || it->second == nullptr)
        throw std::runtime_error("Book not found: " + title);
    return it->second;
}

// Find patron
Patron& Library::findPatronOrThrow(int id) {
    auto it = patronsById.find(id);
    if (it == patronsById.end())
        throw std::runtime_error("Invalid patron ID: " + std::to_string(id));
    return it->second;
}

// Add book to book list
void Library::addBook(std::unique_ptr<Book> b) {
    if (!b) throw std::invalid_argument("Cannot add null book.");
    if (titleIndex.count(b->getTitle()))
        throw std::runtime_error("Book title already exists: " + b->getTitle());

    Book* raw = b.get();
    booksOwned.push_back(std::move(b));
    titleIndex[raw->getTitle()] = raw;
}

// Add patron to patron list
void Library::addPatron(const Patron& p) {
    if (patronsById.count(p.getId()))
        throw std::runtime_error("Patron ID already exists: " + std::to_string(p.getId()));
    patronsById.emplace(p.getId(), p);
}


// Checkout a book
void Library::checkoutBook(int patronId, const std::string& title, int loanDays) {
    Patron& patron = findPatronOrThrow(patronId);
    Book* book = findBookByTitleOrThrow(title);

    if (book->getStatus() == BookStatus::CheckedOut) {
        throw std::runtime_error("Book is not available: " + title);
    }

    book->setStatus(BookStatus::CheckedOut);
    patron.borrowBook(book);

    Date today = Date::now();
    Date due = today.addDays(loanDays);
    transactions.push_back(Transaction::checkout(patronId, title, today, due));
}


// Return a book
void Library::returnBook(int patronId, const std::string& title) {
    Patron& patron = findPatronOrThrow(patronId);
    Book* book = findBookByTitleOrThrow(title);

    if (!patron.hasBorrowedTitle(title))
        throw std::runtime_error("Patron did not borrow that title: " + title);

    patron.returnBook(book);
    book->setStatus(BookStatus::Available);

    transactions.push_back(Transaction::returnBook(patronId, title, Date::now()));
}


// Display all books
void Library::displayBooks() const {
    std::cout << "\n=== BOOKS (" << booksOwned.size() << ") ===\n";
    for (const auto& b : booksOwned) b->displayInfo();
}


// Display all patrons
void Library::displayPatrons() const {
    std::cout << "\n=== PATRONS (" << patronsById.size() << ") ===\n";
    for (const auto& [id, p] : patronsById) {
        p.displayPatron();
    }
}


// Display all transactions
void Library::displayTransactions() const {
    std::cout << "\n=== TRANSACTIONS (" << transactions.size() << ") ===\n";
    for (const auto& t : transactions) t.displayTransaction();
}

// Search book by author
void Library::searchByAuthor(const std::string& authorQuery) const {
    std::cout << "\n=== SEARCH BY AUTHOR: \"" << authorQuery << "\" ===\n";
    bool found = false;
    for (const auto& up : booksOwned) {
        if (up->getAuthor().find(authorQuery) != std::string::npos) {
            up->displayInfo();
            found = true;
        }
    }
    if (!found) std::cout << "(no matches)\n";
}

// Search book by genre
void Library::searchByGenre(Genre g) const {
    std::cout << "\n=== SEARCH BY GENRE: " << toString(g) << " ===\n";
    bool found = false;
    for (const auto& up : booksOwned) {
        if (up->getGenre() == g) {
            up->displayInfo();
            found = true;
        }
    }
    if (!found) std::cout << "(no matches)\n";
}

// Load books, patrons
void Library::loadData(const std::string& booksFile,
                       const std::string& patronsFile)
{
    std::string line;

    // Load books
    loadFromFile(booksFile, [&](std::istream& in) {
        while (std::getline(in, line)) {
            //if (trim(line).empty()) continue;

            std::stringstream ss(line);
            std::string genreStr, title, author, type, extra;

            std::getline(ss, genreStr, ',');
            std::getline(ss, title, ',');
            std::getline(ss, author, ',');
            std::getline(ss, type, ',');
            std::getline(ss, extra);

            genreStr = trim(genreStr);
            title    = trim(title);
            author   = trim(author);
            type     = trim(type);
            extra    = trim(extra);

            Genre genre = genreFromString(genreStr);

            if (type == "EBook") {
                double size = std::stod(extra);
                addBook(std::make_unique<EBook>(title, author, genre, size));
            } else if (type == "PrintedBook") {
                int pages = std::stoi(extra);
                addBook(std::make_unique<PrintedBook>(title, author, genre, pages));
            } else {
                std::cerr << "Skipping line (unknown type): " << line << "\n";
            }
        }
    });

    // Load patrons
    loadFromFile(patronsFile, [&](std::istream& in) {
        while (std::getline(in, line)) {
            if (trim(line).empty()) continue;

            std::stringstream ss(line);
            std::string idStr, name;
            std::getline(ss, idStr, ',');
            std::getline(ss, name);

            idStr = trim(idStr);
            name  = trim(name);

            int id = std::stoi(idStr);
            patronsById.emplace(id, Patron(id, name));
        }
    });
}

// Save data to text files
void Library::saveData(const std::string& booksFile,
                       const std::string& patronsFile,
                       const std::string& transactionsFile) const
{

    // Save books
    saveToFile(booksFile, [&](std::ostream& out) {
        for (const auto& up : booksOwned) {
            const Book& b = *up;
            out << toString(b.getGenre()) << ","
                << b.getTitle() << ","
                << b.getAuthor() << ","
                << b.getType() << ","
                << b.getExtra() << std::endl;
        }
    });

    // Save patrons
    saveToFile(patronsFile, [&](std::ostream& out) {
        for (const auto& [id, p] : patronsById) {
            out << id << "," << p.getName() << std::endl;
        }
    });

    // Save transactions
    saveToFile(transactionsFile, [&](std::ostream& out) {
        for (const auto& t : transactions) {
            out << t.toLogLine() << std::endl;
        }
    }, std::ios::app);
}