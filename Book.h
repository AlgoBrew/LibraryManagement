#pragma once
#include <string>
#include <iostream>

enum class Genre {
    Fiction,
    NonFiction,
    Mystery,
    Science,
    Biography,
    Unknown
};

enum class BookStatus {
    Available,
    CheckedOut
};

// Convert Genre to string
static std::string toString(Genre g) {
    switch (g) {
        case Genre::Fiction: return "Fiction";
        case Genre::NonFiction: return "NonFiction";
        case Genre::Mystery: return "Mystery";
        case Genre::Science: return "Science";
        case Genre::Biography: return "Biography";
        default: return "Unknown";
    }
}

// Convert string to Genre
static Genre genreFromString(const std::string& s) {
    if (s == "Fiction") return Genre::Fiction;
    if (s == "NonFiction") return Genre::NonFiction;
    if (s == "Mystery") return Genre::Mystery;
    if (s == "Science") return Genre::Science;
    if (s == "Biography") return Genre::Biography;
    return Genre::Unknown;
}

// Convert BookStatus to string
static std::string toString(BookStatus st) {
    return (st == BookStatus::Available) ? "Available" : "CheckedOut";
}


class Book {
protected:
    std::string title;
    std::string author;
    Genre genre{Genre::Unknown};
    BookStatus status{BookStatus::Available};

public:
    Book(std::string t, std::string a, Genre g);
    virtual ~Book() = default;

    virtual void displayInfo() const;
    void setStatus(BookStatus s);
    BookStatus getStatus() const;

    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    Genre getGenre() const;

    bool operator==(const Book& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Book& b);

    // Helpful for saving
    virtual std::string getType() const = 0;     // "EBook" or "Printed"
    virtual std::string getExtra() const = 0;  // numeric string of fileSizeMB or pageCount
    virtual std::string extraField() const = 0;  // formatted string of fileSizeMB or pageCount
};
