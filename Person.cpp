#include "Person.h"
#include <iostream>

Person::Person(int id, const std::string& name, const std::string& email)
    : id(id), name(name), email(email) {}

Person::~Person() {}

void Person::displayInfo() const {
    std::cout << "[" << id << "] " << name << " (" << email << ")";
}
