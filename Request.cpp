#include "Request.h"
#include <iostream>
using namespace std;

HospitalList::HospitalList() : head(nullptr) {}


    // TODO (Member 2): delete every node
    HospitalList::~HospitalList() {
    HospitalNode* cur = head;
    while (cur != nullptr) {
        HospitalNode* nxt = cur->next;   // save next before deleting
        delete cur;
        cur = nxt;
    }
    head = nullptr;
}


void HospitalList::insert(const Hospital& h) {
    HospitalNode* node = new HospitalNode{h, head};  // copy data, point to old head
    head = node;

}


   Hospital* HospitalList::findById(const string& id) {
    HospitalNode* cur = head;
    while (cur != nullptr) {
        if (cur->data.id == id)
            return &cur->data;
        cur = cur->next;
    }
    return nullptr;
}

 bool HospitalList::remove(const string& id) {
    HospitalNode* cur = head;
    HospitalNode* prev = nullptr;

    while (cur != nullptr) {
        if (cur->data.id == id) {
            if (prev == nullptr)
                head = cur->next;        // removing the head
            else
                prev->next = cur->next;  // bypass the node
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;                         // id not found
}

void HospitalList::displayPending() const {
    bool any = false;
    cout << "\n--- Hospitals Pending Approval ---\n";
    for (HospitalNode* cur = head; cur != nullptr; cur = cur->next) {
        if (!cur->data.approved) {
            cout << "ID: "   << cur->data.id
                 << " | Name: " << cur->data.name
                 << " | City: " << cur->data.city << "\n";
            any = true;
        }
    }
    if (!any)
        cout << "No hospitals pending approval.\n";
}

HospitalNode* HospitalList::getHead() const { return head; }
