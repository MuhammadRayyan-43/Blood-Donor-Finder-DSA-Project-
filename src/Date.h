#pragma once
#include <string>

// Owner: Member 1
// A calendar date. Eligibility needs "days since last donation",
// so dates are converted to a day count and subtracted.
struct Date {
    int day, month, year;

    Date();                              // 1/1/2000
    Date(int d, int m, int y);

    int toDays() const;                  // date -> number of days (for differences)
    std::string toString() const;        // "15/08/2026"
};

int daysBetween(Date from, Date to);     // to.toDays() - from.toDays()
Date addDays(Date d, int n);             // d + n days
Date today();                            // current date from <ctime>
