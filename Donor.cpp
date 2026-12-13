#include "Donor.h"
#include "Config.h"
#include <iostream>
using namespace std;

Donor::Donor() : age(0), available(true) {}

// O(1)
bool Donor::isEligible(Date onDate) const {
    // TODO (Member 1)
    return false;
}

// O(1)
Date Donor::nextEligibleDate() const {
    // TODO (Member 1)
    return lastDonation;
}

void Donor::display() const {
    // TODO (Member 1)
}
