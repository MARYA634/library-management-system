#include "Loan.h"
#include "Item.h"
#include "Member.h"
#include <iostream>

Loan::Loan(int id, Member* member, Item* item, const Date& borrow)
    : id(id), member(member), item(item), borrowDate(borrow),
      dueDate(borrow + item->getLoanPeriod()), returnDate(borrow), returned(false) {}

Loan::Loan(int id, Member* member, Item* item, const Date& borrow,
           const Date& due, bool returned, const Date& ret)
    : id(id), member(member), item(item), borrowDate(borrow),
      dueDate(due), returnDate(ret), returned(returned) {}

Loan::~Loan() {}

int Loan::daysOverdue(const Date& on) const {
    int d = on - dueDate;          // uses Date::operator-
    return d > 0 ? d : 0;
}

double Loan::closeLoan(const Date& when) {
    returned = true;
    returnDate = when;
    return item->calculateFine(daysOverdue(when));   // polymorphic call
}

void Loan::display() const {
    std::cout << "Loan #" << id << ": " << item->getTitle() << " -> " << member->getName()
              << " | borrowed " << borrowDate << ", due " << dueDate;
    if (returned) std::cout << ", returned " << returnDate;
    else if (daysOverdue(Date()) > 0) std::cout << " (OVERDUE by " << daysOverdue(Date()) << " days)";
    std::cout << "\n";
}
