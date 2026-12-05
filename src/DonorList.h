#pragma once
#include <string>
#include "Donor.h"

// Owner: Member 1
// Doubly linked list holding ALL donors. The hash maps only point into it.
struct DonorNode {
    Donor data;
    DonorNode* prev;
    DonorNode* next;
};

class DonorList {
    DonorNode* head;
    DonorNode* tail;
    int size;
public:
    DonorList();
    ~DonorList();
    DonorList(const DonorList&) = delete;              // never copy the whole list
    DonorList& operator=(const DonorList&) = delete;

    DonorNode* insertAtEnd(const Donor& d);            // O(1), returns the new node
    void removeNode(DonorNode* node);                  // O(1): head, tail, middle, only node
    DonorNode* findById(const std::string& id) const;  // O(n) fallback
    DonorNode* getHead() const;
    int getSize() const;
    int toArray(Donor arr[], int max) const;           // O(n), for sorting reports
    void displayAll() const;                           // O(n)
    void displayBackward() const;                      // O(n), proves prev links work
};
