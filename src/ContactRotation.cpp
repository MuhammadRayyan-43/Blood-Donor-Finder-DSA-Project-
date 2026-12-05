#include "ContactRotation.h"
using namespace std;

ContactRotation::ContactRotation() : current(nullptr) {}
ContactRotation::~ContactRotation() { clear(); }

bool ContactRotation::isEmpty() const { return current == nullptr; }

void ContactRotation::add(DonorNode* d) {
    // TODO (Member 2)
}

DonorNode* ContactRotation::nextDonor() {
    // TODO (Member 2)
    return nullptr;
}

void ContactRotation::remove(DonorNode* d) {
    // TODO (Member 2)
}

void ContactRotation::clear() {
    // TODO (Member 2): delete every node (use do-while), then current = nullptr
}
