#pragma once
#include <string>
#include "Book.h"


class EBook: public Book {
private:
    double fileSizeMB;

public:
    EBook(std::string t, std::string a, Genre g, double size);
    void displayInfo() const override;
    std::string getType() const override;
    std::string extraField() const override;
    
    //std::string getExtra() const override;
    std::string getExtra() const override;

    double getFileSizeMB() const;

};
