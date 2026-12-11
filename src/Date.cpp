#include "Date.h"
#include <ctime>
using namespace std;

static bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int daysInMonth(int month, int year) {
    const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year))
        return 29;
    return DAYS[month - 1];
}

static string twoDigits(int n) {
    if (n < 10)
        return "0" + to_string(n);
    return to_string(n);
}

Date::Date() : day(1), month(1), year(2000) {}
Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}


int Date::toDays() const {
    int y = year - 1;                                 
    int days = y * 365 + y / 4 - y / 100 + y / 400;     

    for (int m = 1; m < month; m++)                     
        days += daysInMonth(m, year);

    days += day;                                       
    return days;
}


string Date::toString() const {
    return twoDigits(day) + "/" + twoDigits(month) + "/" + to_string(year);
}

int daysBetween(Date from, Date to) {
    return to.toDays() - from.toDays();
}

Date addDays(Date d, int n) {
    for (int i = 0; i < n; i++) {
        d.day++;                                       
        if (d.day > daysInMonth(d.month, d.year)) {   
            d.day = 1;
            d.month++;
            if (d.month > 12) {                      
                d.month = 1;
                d.year++;
            }
        }
    }
    return d; 
}


Date today() {
    time_t now = time(nullptr);                     
    tm* local = localtime(&now);                       
    return Date(local->tm_mday,                         
                local->tm_mon + 1,                      
                local->tm_year + 1900);   
}
