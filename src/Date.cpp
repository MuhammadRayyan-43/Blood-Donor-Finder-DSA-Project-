#include "Date.h"
#include <ctime>
using namespace std;

Date::Date() : day(1), month(1), year(2000) {}
Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

// O(1): days since a fixed start (use a days-per-month table, add leap days)
int Date::toDays() const {
    // TODO (Member 1)
    return 0;
}

// O(1): "dd/mm/yyyy"
string Date::toString() const {
    // TODO (Member 1)
    return "";
}

int daysBetween(Date from, Date to) {
    return to.toDays() - from.toDays();
}

// O(n): add n days (simplest: add one day at a time, handle month/year rollover)
Date addDays(Date d, int n) {
    // TODO (Member 1)
    return d;
}

// O(1): today's date using time() and localtime()
Date today() {
    // TODO (Member 1)
    return Date();
}
