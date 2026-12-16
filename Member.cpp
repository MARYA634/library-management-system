#include "Member.h"
#include <iostream>

Member::Member(int id, const std::string& name, const std::string& email)
    : Person(id, name, email), borrowedCount(0) {}

Member::~Member() {}

void Member::displayInfo() const {
    Person::displayInfo();
    std::cout << " - borrowed " << borrowedCount << "/" << MAX_LOANS << "\n";
}
