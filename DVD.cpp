#include "DVD.h"
#include <iostream>

DVD::DVD(int id, const std::string& title, int minutes) : Item(id, title), minutes(minutes) {}
DVD::~DVD() {}

double DVD::calculateFine(int daysOverdue) const {
    if (daysOverdue <= 0) return 0.0;
    return Item::calculateFine(daysOverdue) + 0.500;
}

void DVD::displayInfo() const {
    Item::displayInfo();
    std::cout << "      Duration: " << minutes << " min | Loan: " << getLoanPeriod() << " days\n";
}
