#include "Donor.h"
#include "Config.h"
#include <iostream>
using namespace std;


Donor::Donor() : age(0), available(true) {}




bool Donor::isEligible(Date onDate) const {
    if (!available)                                      
        return false;
    int daysSince = daysBetween(lastDonation, onDate);    
    return daysSince >= ELIGIBLE_DAYS;                    
}

Date Donor::nextEligibleDate() const {
    return addDays(lastDonation, ELIGIBLE_DAYS);
}

void Donor::display() const {
    cout << "ID:            " << id << endl;
    cout << "Name:          " << name << endl;
    cout << "Blood group:   " << bloodGroup << endl;
    cout << "Age:           " << age << endl;
    cout << "Phone:         " << phone << endl;
    cout << "City / area:   " << city << " / " << area << endl;
    cout << "Last donation: " << lastDonation.toString() << endl;
    cout << "Available:     " << (available ? "Yes" : "No") << endl;
    cout << "Donations:     " << history.totalDonations() << endl;
}