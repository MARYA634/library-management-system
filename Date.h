// Date.h - simple calendar date. Demonstrates OPERATOR OVERLOADING.
#pragma once
#include <iostream>
#include <string>

class Date {
private:
    int day, month, year;
    static long toDays(int y, int m, int d);            // calendar -> day number
    static void fromDays(long z, int& y, int& m, int& d); // day number -> calendar
public:
    Date();                          // today's date
    Date(int d, int m, int y);       // throws InvalidInputException if invalid
    static Date today();
    static Date fromString(const std::string& s);   // "dd-mm-yyyy"

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
    std::string toString() const;

    // Operator overloading
    int  operator-(const Date& other) const;  // number of days between two dates
    Date operator+(int days) const;           // date N days later
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Date& d);
};
