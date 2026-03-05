#pragma once
#include "Book.h"

class PrintedBook: public Book {
private:
    int pageCount;

public:
    PrintedBook(std::string t, std::string a, Genre g, int pages);
    void displayInfo() const override;
    std::string getType() const override;
    std::string extraField() const override;
    //std::string getExtra() const override;
    std::string getExtra() const override;


    int getPageCount() const;
    
};