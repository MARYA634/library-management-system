// Book.h - INHERITS from Item.
#pragma once
#include "Item.h"

class Book : public Item {
private:
    std::string author;
public:
    Book(int id, const std::string& title, const std::string& author);
    ~Book() override;
    std::string getType() const override { return "Book"; }
    int getLoanPeriod() const override { return 14; }
    double getDailyFine() const override { return 0.100; }
    std::string getExtra() const override { return author; }
    void displayInfo() const override;
};
