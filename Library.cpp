#include "Library.h"
#include "Book.h"
#include "DVD.h"
#include "Exceptions.h"
#include "Loan.h"
#include "Magazine.h"
#include "Member.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

static std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
    return s;
}

static std::vector<std::string> split(const std::string& line, char sep) {
    std::vector<std::string> parts;
    std::string part;
    std::istringstream in(line);
    while (std::getline(in, part, sep)) parts.push_back(part);
    return parts;
}

Library::Library(const std::string& name)
    : name(name), itemCounter(1), memberCounter(1), loanCounter(1) {}

// Destructor: releases every object the library owns (no memory leaks).
Library::~Library() {
    for (Loan* l : loans) delete l;
    for (Item* i : items) delete i;          // virtual destructor -> correct derived destructor runs
    for (Member* m : members) delete m;
}

void Library::addItem(Item* item) {
    for (const Item* existing : items)
        if (*existing == *item) throw LibraryException("An item with that ID already exists");
    items.push_back(item);
}

void Library::removeItem(int itemId) {
    Item* item = findItem(itemId);
    if (!item->isAvailable()) throw ItemNotAvailableException(item->getTitle() + " (currently on loan, cannot remove)");
    // remove old (returned) loan records that point to this item
    for (auto it = loans.begin(); it != loans.end();) {
        if ((*it)->getItem() == item) { delete *it; it = loans.erase(it); }
        else ++it;
    }
    items.erase(std::find(items.begin(), items.end(), item));
    delete item;
}

void Library::addMember(Member* member) {
    for (const Member* m : members)
        if (m->getId() == member->getId()) throw LibraryException("A member with that ID already exists");
    members.push_back(member);
}

Item* Library::findItem(int id) const {
    for (Item* i : items) if (i->getId() == id) return i;
    throw ItemNotFoundException(id);
}

Member* Library::findMember(int id) const {
    for (Member* m : members) if (m->getId() == id) return m;
    throw MemberNotFoundException(id);
}

std::vector<Item*> Library::searchItems(const std::string& keyword) const {
    std::vector<Item*> result;
    std::string k = lower(keyword);
    for (Item* i : items)
        if (lower(i->getTitle()).find(k) != std::string::npos ||
            lower(i->getExtra()).find(k) != std::string::npos)
            result.push_back(i);
    return result;
}

Loan* Library::borrowItem(int memberId, int itemId, const Date& when) {
    Member* member = findMember(memberId);
    Item* item = findItem(itemId);
    if (!item->isAvailable()) throw ItemNotAvailableException(item->getTitle());
    if (!member->canBorrow()) throw LoanLimitException(member->getName(), Member::MAX_LOANS);
    Loan* loan = new Loan(loanCounter++, member, item, when);
    loans.push_back(loan);
    item->setAvailable(false);
    member->incrementBorrowed();
    return loan;
}

Loan* Library::findActiveLoan(int itemId) const {
    for (Loan* l : loans)
        if (!l->isReturned() && l->getItem()->getId() == itemId) return l;
    return nullptr;
}

double Library::returnItem(int itemId, const Date& when) {
    findItem(itemId);   // throws if the item does not exist
    Loan* loan = findActiveLoan(itemId);
    if (!loan) throw LibraryException("That item is not currently on loan");
    double fine = loan->closeLoan(when);
    loan->getItem()->setAvailable(true);
    loan->getMember()->decrementBorrowed();
    return fine;
}

void Library::listItems() const {
    if (items.empty()) { std::cout << "(no items)\n"; return; }
    for (const Item* i : items) i->displayInfo();   // polymorphic call
}

void Library::listMembers() const {
    if (members.empty()) { std::cout << "(no members)\n"; return; }
    for (const Member* m : members) m->displayInfo();
}

void Library::listLoans(bool activeOnly) const {
    bool any = false;
    for (const Loan* l : loans)
        if (!activeOnly || !l->isReturned()) { l->display(); any = true; }
    if (!any) std::cout << "(no loans)\n";
}

void Library::listMemberLoans(int memberId) const {
    bool any = false;
    for (const Loan* l : loans)
        if (l->getMember()->getId() == memberId) { l->display(); any = true; }
    if (!any) std::cout << "(no loans)\n";
}

// File format (one record per line, fields separated by '|'):
//   I|type|id|title|available|extra      M|id|name|email      L|id|memberId|itemId|borrow|due|returned|returnDate
void Library::saveToFile(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) throw LibraryException("Cannot write to file " + filename);
    for (const Item* i : items)
        out << "I|" << i->getType() << '|' << i->getId() << '|' << i->getTitle() << '|'
            << i->isAvailable() << '|' << i->getExtra() << '\n';
    for (const Member* m : members)
        out << "M|" << m->getId() << '|' << m->getName() << '|' << m->getEmail() << '\n';
    for (const Loan* l : loans)
        out << "L|" << l->getId() << '|' << l->getMember()->getId() << '|' << l->getItem()->getId() << '|'
            << l->getBorrowDate() << '|' << l->getDueDate() << '|' << l->isReturned() << '|'
            << l->getReturnDate() << '\n';
}

bool Library::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::vector<std::string> f = split(line, '|');
        try {
            if (f[0] == "I" && f.size() >= 6) {
                int id = std::stoi(f[2]);
                Item* item = nullptr;
                if (f[1] == "Book") item = new Book(id, f[3], f[5]);
                else if (f[1] == "Magazine") item = new Magazine(id, f[3], f[5]);
                else if (f[1] == "DVD") item = new DVD(id, f[3], std::stoi(f[5]));
                else throw InvalidInputException("Unknown item type: " + f[1]);
                item->setAvailable(f[4] == "1");
                addItem(item);
                itemCounter = std::max(itemCounter, id + 1);
            } else if (f[0] == "M" && f.size() >= 4) {
                int id = std::stoi(f[1]);
                addMember(new Member(id, f[2], f[3]));
                memberCounter = std::max(memberCounter, id + 1);
            } else if (f[0] == "L" && f.size() >= 8) {
                int id = std::stoi(f[1]);
                Member* m = findMember(std::stoi(f[2]));
                Item* it = findItem(std::stoi(f[3]));
                bool returned = (f[6] == "1");
                loans.push_back(new Loan(id, m, it, Date::fromString(f[4]), Date::fromString(f[5]),
                                         returned, Date::fromString(f[7])));
                if (!returned) m->incrementBorrowed();
                loanCounter = std::max(loanCounter, id + 1);
            } else {
                throw InvalidInputException("Malformed line in data file");
            }
        } catch (const std::invalid_argument&) {
            throw InvalidInputException("Malformed number in data file");
        }
    }
    return true;
}
