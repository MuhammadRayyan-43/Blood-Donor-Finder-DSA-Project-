#include "Request.h"
#include <iostream>
using namespace std;

HospitalList::HospitalList() : head(nullptr) {}

HospitalList::~HospitalList() {
    // TODO (Member 2): delete every node
}

void HospitalList::insert(const Hospital& h) {
    // TODO (Member 2)
}

Hospital* HospitalList::findById(const string& id) {
    // TODO (Member 2)
    return nullptr;
}

bool HospitalList::remove(const string& id) {
    // TODO (Member 2)
    return false;
}

void HospitalList::displayPending() const {
    // TODO (Member 2)
}

HospitalNode* HospitalList::getHead() const { return head; }
