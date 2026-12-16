#include "ContactRotation.h"
using namespace std;

ContactRotation::ContactRotation() : current(nullptr) {}
ContactRotation::~ContactRotation() { clear(); }

bool ContactRotation::isEmpty() const { return current == nullptr; }

void ContactRotation::add(DonorNode* d) {
    CNode* node = new CNode{d, nullptr};
    if (current == nullptr) {            // empty -> points to itself
        node->next = node;
        current = node;
    } else {
        node->next = current->next;      // insert after current
        current->next = node;
        current = node;                  // new donor counts as "last contacted",
                                         // so they are contacted last in the round
    }
}

DonorNode* ContactRotation::nextDonor() {
    if (current == nullptr) return nullptr;
    current = current->next;             // move one step around the circle
    return current->donor;
}

void ContactRotation::remove(DonorNode* d) {
    if (current == nullptr) return;

    CNode* prev = current;
    CNode* cur = current->next;
    do {
        if (cur->donor == d) {
            if (cur == prev) {           // only one node in the circle
                current = nullptr;
            } else {
                prev->next = cur->next;  // bypass the node
                if (cur == current)      // don't leave current dangling
                    current = prev;
            }
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    } while (prev != current);           // stop after checking every node
}

void ContactRotation::clear() {
    if (current == nullptr) return;

    CNode* last = current;
    CNode* cur = current->next;
    bool done;
    do {
        CNode* nxt = cur->next;
        done = (cur == last);            // check BEFORE deletingg
        delete cur;
        cur = nxt;
    } while (!done);
    current = nullptr;
}