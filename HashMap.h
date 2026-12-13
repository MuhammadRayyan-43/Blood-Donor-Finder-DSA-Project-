#pragma once
#include <string>
#include "Config.h"
#include "DonorList.h"

// Owner: Member 1

// One entry in a chain. It stores a POINTER into the DonorList (no copy).
struct HashNode {
    std::string key;
    DonorNode* donor;
    HashNode* next;
};

// ID -> donor, separate chaining. Used for login, delete, accept/decline.
class DonorHashMap {
    HashNode* table[HASH_SIZE];
    int hashFunction(const std::string& key) const;      // O(length of key)
public:
    DonorHashMap();
    ~DonorHashMap();
    DonorHashMap(const DonorHashMap&) = delete;
    DonorHashMap& operator=(const DonorHashMap&) = delete;

    void insert(const std::string& key, DonorNode* donor); // O(1)
    DonorNode* search(const std::string& key) const;        // O(1) average
    void remove(const std::string& key);                    // O(1) average, does NOT delete the donor
};

// Blood group -> all donors of that group. Direct addressing: 8 fixed slots.
class GroupIndex {
    HashNode* groups[NUM_GROUPS];
public:
    GroupIndex();
    ~GroupIndex();
    GroupIndex(const GroupIndex&) = delete;
    GroupIndex& operator=(const GroupIndex&) = delete;

    static int groupIndex(const std::string& group);        // "O-"=0 ... "AB+"=7, -1 if invalid
    void add(DonorNode* d);
    void remove(DonorNode* d);
    HashNode* getGroup(const std::string& group) const;     // chain of donors in that group
};
