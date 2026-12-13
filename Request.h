#pragma once
#include <string>

// Owner: Member 2

class Hospital {
public:
    std::string id, password, name, city;
    bool approved = false;             // Admin must approve before posting requests
};

struct HospitalNode {
    Hospital data;
    HospitalNode* next;
};

// Singly linked list of hospitals
class HospitalList {
    HospitalNode* head;
public:
    HospitalList();
    ~HospitalList();
    HospitalList(const HospitalList&) = delete;
    HospitalList& operator=(const HospitalList&) = delete;

    void insert(const Hospital& h);                 // O(1)
    Hospital* findById(const std::string& id);      // O(h)
    bool remove(const std::string& id);             // O(h)
    void displayPending() const;                    // hospitals waiting for approval
    HospitalNode* getHead() const;                  // FileManager walks it to save
};

class Request {
public:
    int requestId = 0;
    std::string hospitalId, bloodGroup, city;
    std::string status = "pending";    // pending / fulfilled / cancelled
    int unitsNeeded = 0, unitsReceived = 0;
    bool emergency = false;
};
