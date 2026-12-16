// Library.h - the controller class. Demonstrates COMPOSITION and POINTERS:
// the Library OWNS vectors of Item*, Member* and Loan* and deletes them in its destructor.
#pragma once
#include "Date.h"
#include <string>
#include <vector>

class Item;
class Member;
class Loan;

class Library {
private:
    std::string name;
    std::vector<Item*> items;       // polymorphic storage (Book*, Magazine*, DVD* via Item*)
    std::vector<Member*> members;
    std::vector<Loan*> loans;
    int itemCounter, memberCounter, loanCounter;
public:
    explicit Library(const std::string& name);
    ~Library();
    Library(const Library&) = delete;              // owns raw pointers -> no copying
    Library& operator=(const Library&) = delete;

    const std::string& getName() const { return name; }
    int nextItemId() { return itemCounter++; }
    int nextMemberId() { return memberCounter++; }

    // Catalogue / member management
    void addItem(Item* item);
    void removeItem(int itemId);
    void addMember(Member* member);
    Item* findItem(int id) const;                  // throws ItemNotFoundException
    Member* findMember(int id) const;              // throws MemberNotFoundException
    std::vector<Item*> searchItems(const std::string& keyword) const;

    // Borrowing
    Loan* borrowItem(int memberId, int itemId, const Date& when = Date());
    double returnItem(int itemId, const Date& when = Date());
    Loan* findActiveLoan(int itemId) const;

    // Reports
    void listItems() const;
    void listMembers() const;
    void listLoans(bool activeOnly) const;
    void listMemberLoans(int memberId) const;

    // Persistence
    void saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);   // false if file does not exist
};
