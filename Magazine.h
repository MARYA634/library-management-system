// Magazine.h - INHERITS from Item. Overrides calculateFine (fine is capped).
#pragma once
#include "Item.h"

class Magazine : public Item {
private:
    std::string issue;
public:
    Magazine(int id, const std::string& title, const std::string& issue);
    ~Magazine() override;
    std::string getType() const override { return "Magazine"; }
    int getLoanPeriod() const override { return 7; }
    double getDailyFine() const override { return 0.050; }
    std::string getExtra() const override { return issue; }
    double calculateFine(int daysOverdue) const override;   // capped at 1.000 OMR
    void displayInfo() const override;
};
