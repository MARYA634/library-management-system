// DVD.h - INHERITS from Item. Overrides calculateFine (adds a late handling fee).
#pragma once
#include "Item.h"

class DVD : public Item {
private:
    int minutes;
public:
    DVD(int id, const std::string& title, int minutes);
    ~DVD() override;
    std::string getType() const override { return "DVD"; }
    int getLoanPeriod() const override { return 3; }
    double getDailyFine() const override { return 0.250; }
    std::string getExtra() const override { return std::to_string(minutes); }
    double calculateFine(int daysOverdue) const override;   // + 0.500 OMR handling fee
    void displayInfo() const override;
};
