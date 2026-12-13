#include "DonorList.h"
#include <iostream>
using namespace std;

DonorList::DonorList() : head(nullptr), tail(nullptr), size(0) {}

DonorList::~DonorList() {
    // TODO (Member 1): delete every node
}

DonorNode* DonorList::insertAtEnd(const Donor& d) {
    // TODO (Member 1)
    return nullptr;
}

void DonorList::removeNode(DonorNode* node) {
    // TODO (Member 1)
}

DonorNode* DonorList::findById(const string& id) const {
    // TODO (Member 1)
    return nullptr;
}

DonorNode* DonorList::getHead() const { return head; }
int DonorList::getSize() const { return size; }

int DonorList::toArray(Donor arr[], int max) const {
    // TODO (Member 1)
    return 0;
}

void DonorList::displayAll() const {
    // TODO (Member 1)
}

void DonorList::displayBackward() const {
    // TODO (Member 1)
}
