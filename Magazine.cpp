#include "Magazine.h"
#include <iostream>

Magazine::Magazine(int id, const std::string& title, const std::string& issue)
    : Item(id, title), issue(issue) {}
Magazine::~Magazine() {}

double Magazine::calculateFine(int daysOverdue) const {
    double fine = Item::calculateFine(daysOverdue);
    return fine > 1.000 ? 1.000 : fine;
}

void Magazine::displayInfo() const {
    Item::displayInfo();
    std::cout << "      Issue: " << issue << " | Loan: " << getLoanPeriod() << " days\n";
}
