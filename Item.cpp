#include "Item.h"
#include <iomanip>
#include <iostream>
#include <sstream>

Item::Item(int id, const std::string& title) : id(id), title(title), available(true) {}
Item::~Item() {}

double Item::calculateFine(int daysOverdue) const {
    return daysOverdue > 0 ? daysOverdue * getDailyFine() : 0.0;
}

void Item::displayInfo() const {
    std::cout << "[" << id << "] " << getType() << " - " << title
              << " (" << (available ? "Available" : "On loan") << ")\n";
}

std::string Item::formatMoney(double amount) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(3) << amount << " OMR";
    return os.str();
}
