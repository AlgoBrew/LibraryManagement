#include <string>
#include <exception>
#include <iostream>
#include <limits>
#include "Book.h"
#include "EBook.h"
#include "PrintedBook.h"
#include "Patron.h"
#include "Transaction.h"
#include "Library.h"

static void clearLine() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static Genre promptGenre() {
    std::cout << "Genre (Fiction/NonFiction/Mystery/Science/Biography): ";
    std::string s;
    std::getline(std::cin, s);
    return genreFromString(s); 
}

int main() {
    try {
        Library lib;
        lib.loadData(); // Default books.txt patrons.txt

        while (true) {
            std::cout << "\n===== Library Menu =====\n"
                      << "1) Display books\n"
                      << "2) Display patrons\n"
                      << "3) Display transactions\n"
                      << "4) Checkout book\n"
                      << "5) Return book\n"
                      << "6) Search by author\n"
                      << "7) Search by genre\n"
                      << "8) Save\n"
                      << "9) Save & Exit\n"
                      << "0) Exit (no save)\n"
                      << "Choose: ";

            int choice;
            if (!(std::cin >> choice)) {
                std::cin.clear();
                clearLine();
                std::cout << "Invalid input.\n";
                continue;
            }
            clearLine();

            try {
                if (choice == 1) lib.displayBooks();
                else if (choice == 2) lib.displayPatrons();
                else if (choice == 3) lib.displayTransactions();
                else if (choice == 4) {
                    int id;
                    std::string title;
                    std::cout << "Patron ID: ";
                    std::cin >> id; clearLine();
                    std::cout << "Book title: ";
                    std::getline(std::cin, title);
                    lib.checkoutBook(id, title);
                    std::cout << "Checked out.\n";
                }
                else if (choice == 5) {
                    int id;
                    std::string title;
                    std::cout << "Patron ID: ";
                    std::cin >> id; clearLine();
                    std::cout << "Book title: ";
                    std::getline(std::cin, title);
                    lib.returnBook(id, title);
                    std::cout << "Returned.\n";
                }
                else if (choice == 6) {
                    std::string author;
                    std::cout << "Author query: ";
                    std::getline(std::cin, author);
                    lib.searchByAuthor(author);
                }
                else if (choice == 7) {
                    Genre g = promptGenre();
                    lib.searchByGenre(g);
                }
                else if (choice == 8) {
                    lib.saveData();
                    std::cout << "Saved.\n";
                }
                else if (choice == 9) {
                    lib.saveData();
                    std::cout << "Saved. Bye.\n";
                    break;
                }
                else if (choice == 0) {
                    std::cout << "Bye.\n";
                    break;
                }
                else {
                    std::cout << "Unknown option.\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Operation error: " << e.what() << "\n";
            }
        }

    } catch (const std::exception& e) {
        std::cout << "Application Error: " << e.what() << "\n";
    }
}









// int main() {
//     Library library;
//     try {
//         library.loadData();
//         library.displayBooks();
//         library.displayPatrons();

//         library.checkoutBook(1, "The Great Gatsby");
//         library.returnBook(1, "The Great Gatsby");
//         library.saveData();
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Application Error: " << e.what() << std::endl;

//     }

//     return 0;

// }