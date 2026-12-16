// Item.h - abstract base class for everything the library lends.
// Demonstrates POLYMORPHISM: derived classes override the virtual functions.
#pragma once
#include <string>

class Item {
private:
    int id;
    std::string title;
    bool available;
public:
    Item(int id, const std::string& title);
    virtual ~Item();

    int getId() const { return id; }
    const std::string& getTitle() const { return title; }
    bool isAvailable() const { return available; }
    void setAvailable(bool a) { available = a; }

    // Pure virtual functions: every item type must define these
    virtual std::string getType() const = 0;
    virtual int getLoanPeriod() const = 0;       // days
    virtual double getDailyFine() const = 0;
    virtual std::string getExtra() const = 0;    // author / issue / duration

    // Virtual with a default behaviour that subclasses may override
    virtual double calculateFine(int daysOverdue) const;
    virtual void displayInfo() const;

    bool operator==(const Item& other) const { return id == other.id; }  // operator overloading
    static std::string formatMoney(double amount);
};
