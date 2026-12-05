#pragma once
#include "DonorList.h"

// Owner: Member 2
// Circular linked list: matching donors are contacted in turn.
struct CNode {
    DonorNode* donor;
    CNode* next;
};

class ContactRotation {
    CNode* current;                      // last donor contacted
public:
    ContactRotation();
    ~ContactRotation();
    ContactRotation(const ContactRotation&) = delete;
    ContactRotation& operator=(const ContactRotation&) = delete;

    bool isEmpty() const;
    void add(DonorNode* d);              // empty -> node points to itself
    DonorNode* nextDonor();              // move one step around the circle
    void remove(DonorNode* d);
    void clear();
};
