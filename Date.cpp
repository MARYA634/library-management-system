#include "Date.h"
#include "Exceptions.h"
#include <ctime>
#include <iomanip>
#include <sstream>

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }
static int daysInMonth(int y, int m) {
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && isLeap(y)) ? 29 : d[m - 1];
}

Date::Date() { *this = today(); }

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {
    if (y < 1900 || y > 2200 || m < 1 || m > 12 || d < 1 || d > daysInMonth(y, m))
        throw InvalidInputException("Invalid date");
}

Date Date::today() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    return Date(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

Date Date::fromString(const std::string& s) {
    std::istringstream in(s);
    int d, m, y; char a, b;
    if (!(in >> d >> a >> m >> b >> y) || a != '-' || b != '-')
        throw InvalidInputException("Bad date format (expected dd-mm-yyyy): " + s);
    return Date(d, m, y);
}

// Days-from-civil algorithm (counts days since 1970-01-01).
long Date::toDays(int y, int m, int d) {
    y -= m <= 2;
    long era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = (unsigned)(y - era * 400);
    unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (long)doe - 719468;
}

void Date::fromDays(long z, int& y, int& m, int& d) {
    z += 719468;
    long era = (z >= 0 ? z : z - 146096) / 146097;
    unsigned doe = (unsigned)(z - era * 146097);
    unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long yy = (long)yoe + era * 400;
    unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    unsigned mp = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp < 10 ? mp + 3 : mp - 9);
    y = (int)(yy + (m <= 2));
}

std::string Date::toString() const {
    std::ostringstream os;
    os << std::setfill('0') << std::setw(2) << day << '-' << std::setw(2) << month << '-' << year;
    return os.str();
}

int Date::operator-(const Date& o) const {
    return (int)(toDays(year, month, day) - toDays(o.year, o.month, o.day));
}

Date Date::operator+(int days) const {
    int y, m, d;
    fromDays(toDays(year, month, day) + days, y, m, d);
    return Date(d, m, y);
}

bool Date::operator<(const Date& o) const { return (*this - o) < 0; }
bool Date::operator==(const Date& o) const { return (*this - o) == 0; }

std::ostream& operator<<(std::ostream& os, const Date& d) { return os << d.toString(); }
