// Librarian.h - staff member who manages the catalogue and members. INHERITS from Person.
#pragma once
#include "Person.h"

class Library;
class Item;
class Member;

class Librarian : public Person {
public:
    Librarian(int id, const std::string& name, const std::string& email);
    ~Librarian() override;

    // Librarian actions (the Library does the actual storage)
    void addItem(Library& lib, Item* item) const;
    void removeItem(Library& lib, int itemId) const;
    void registerMember(Library& lib, Member* member) const;

    void displayInfo() const override;
    std::string getRole() const override { return "Librarian"; }
};
