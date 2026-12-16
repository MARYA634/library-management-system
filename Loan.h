// Loan.h - records one borrowing. Demonstrates COMPOSITION: a Loan HAS Date objects
// (and uses pointers to the Member and Item it refers to).
#pragma once
#include "Date.h"

class Member;
class Item;

class Loan {
private:
    int id;
    Member* member;      // not owned (Library owns members)
    Item* item;          // not owned (Library owns items)
    Date borrowDate;     // composition
    Date dueDate;        // composition
    Date returnDate;     // composition
    bool returned;
public:
    Loan(int id, Member* member, Item* item, const Date& borrowDate);           // new loan
    Loan(int id, Member* member, Item* item, const Date& borrowDate,
         const Date& dueDate, bool returned, const Date& returnDate);           // loaded from file
    ~Loan();

    int getId() const { return id; }
    Member* getMember() const { return member; }
    Item* getItem() const { return item; }
    const Date& getBorrowDate() const { return borrowDate; }
    const Date& getDueDate() const { return dueDate; }
    const Date& getReturnDate() const { return returnDate; }
    bool isReturned() const { return returned; }

    int daysOverdue(const Date& on) const;
    double closeLoan(const Date& when);   // marks returned, returns the fine
    void display() const;
};
