#pragma once
#include <string>
#include "Date.h"
#include "Stacks.h"

// Owner: Member 1
class Donor {
public:
    std::string id, password, name, cnic, phone, bloodGroup, city, area;
    int age;
    Date lastDonation;
    bool available;
    HistoryStack history;                     // Member 4's linked-list stack

    Donor();
    bool isEligible(Date onDate) const;       // available && ELIGIBLE_DAYS since last donation
    Date nextEligibleDate() const;            // lastDonation + ELIGIBLE_DAYS
    void display() const;
};
