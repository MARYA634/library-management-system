#include "Book.h"
#include <iostream>

Book::Book(int id, const std::string& title, const std::string& author)
    : Item(id, title), author(author) {}
Book::~Book() {}

void Book::displayInfo() const {
    Item::displayInfo();
    std::cout << "      Author: " << author << " | Loan: " << getLoanPeriod() << " days\n";
}
