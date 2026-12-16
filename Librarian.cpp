#include "Librarian.h"
#include "Library.h"
#include <iostream>

Librarian::Librarian(int id, const std::string& name, const std::string& email)
    : Person(id, name, email) {}

Librarian::~Librarian() {}

void Librarian::addItem(Library& lib, Item* item) const { lib.addItem(item); }
void Librarian::removeItem(Library& lib, int itemId) const { lib.removeItem(itemId); }
void Librarian::registerMember(Library& lib, Member* member) const { lib.addMember(member); }

void Librarian::displayInfo() const {
    Person::displayInfo();
    std::cout << " - Librarian\n";
}
