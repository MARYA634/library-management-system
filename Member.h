// Member.h - a library member. INHERITS from Person.
#pragma once
#include "Person.h"

class Member : public Person {
private:
    int borrowedCount;
public:
    static const int MAX_LOANS = 3;

    Member(int id, const std::string& name, const std::string& email);
    ~Member() override;

    int getBorrowedCount() const { return borrowedCount; }
    bool canBorrow() const { return borrowedCount < MAX_LOANS; }
    void incrementBorrowed() { ++borrowedCount; }
    void decrementBorrowed() { if (borrowedCount > 0) --borrowedCount; }

    void displayInfo() const override;       // overrides Person::displayInfo
    std::string getRole() const override { return "Member"; }
};
