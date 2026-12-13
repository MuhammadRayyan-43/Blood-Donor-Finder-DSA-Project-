#include "DonorList.h"
#include <iostream>
using namespace std;

DonorList::DonorList() : head(nullptr), tail(nullptr), size(0) {}

DonorList::~DonorList() {
    DonorNode* curr = head;
    while (curr != nullptr) {
        DonorNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
}

DonorNode* DonorList::insertAtEnd(const Donor& d) {
    DonorNode* newNode = new DonorNode;
    newNode->data = d;
    newNode->prev = tail;
    newNode->next = nullptr;

    if (head == nullptr)
        head = newNode;
    else
        tail->next = newNode;

    tail = newNode;
    size++;
    return newNode;
}

void DonorList::removeNode(DonorNode* node) {
    if (node == nullptr)
        return;

    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    delete node;
    size--;
}

DonorNode* DonorList::findById(const string& id) const {
    DonorNode* curr = head;
    while (curr != nullptr) {
        if (curr->data.id == id)
            return curr;
        curr = curr->next;
    }
    return nullptr;
}

DonorNode* DonorList::getHead() const { return head; }
int DonorList::getSize() const { return size; }

int DonorList::toArray(Donor arr[], int max) const {
    int count = 0;
    DonorNode* curr = head;
    while (curr != nullptr && count < max) {
        arr[count] = curr->data;
        count++;
        curr = curr->next;
    }
    return count;
}

void DonorList::displayAll() const {
    if (head == nullptr) {
        cout << "No donors registered." << endl;
        return;
    }
    DonorNode* curr = head;
    while (curr != nullptr) {
        cout << curr->data.id << "  " << curr->data.name << "  "
             << curr->data.bloodGroup << "  " << curr->data.city << endl;
        curr = curr->next;
    }
}

void DonorList::displayBackward() const {
    if (tail == nullptr) {
        cout << "No donors registered." << endl;
        return;
    }
    DonorNode* curr = tail;
    while (curr != nullptr) {
        cout << curr->data.id << "  " << curr->data.name << "  "
             << curr->data.bloodGroup << "  " << curr->data.city << endl;
        curr = curr->prev;
    }
}