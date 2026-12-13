#include "HashMap.h"
using namespace std;

static void freeChain(HashNode* curr) {
    while (curr != nullptr) {
        HashNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
}

// ========== DonorHashMap ==========

DonorHashMap::DonorHashMap() {
    for (int i = 0; i < HASH_SIZE; i++)
        table[i] = nullptr;
}

// O(n): free every chain node (the donors stay in the DonorList)
DonorHashMap::~DonorHashMap() {
    for (int i = 0; i < HASH_SIZE; i++)
        freeChain(table[i]);
}

// O(length of key): ID text -> bucket number 0 to HASH_SIZE - 1
int DonorHashMap::hashFunction(const string& key) const {
    unsigned long h = 0;
    for (int i = 0; i < key.length(); i++)
        h = h * 31 + key[i];
    return h % HASH_SIZE;
}

// O(1): add at the front of the key's bucket
void DonorHashMap::insert(const string& key, DonorNode* donor) {
    int index = hashFunction(key);
    HashNode* newNode = new HashNode;
    newNode->key = key;
    newNode->donor = donor;
    newNode->next = table[index];
    table[index] = newNode;
}

// O(1) average, O(n) worst: walk only the key's bucket
DonorNode* DonorHashMap::search(const string& key) const {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    while (curr != nullptr) {
        if (curr->key == key)
            return curr->donor;
        curr = curr->next;
    }
    return nullptr;
}

// O(1) average: unlink the key from its chain (does not delete the donor)
void DonorHashMap::remove(const string& key) {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    HashNode* prev = nullptr;

    while (curr != nullptr && curr->key != key) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr)
        return;

    if (prev == nullptr)
        table[index] = curr->next;
    else
        prev->next = curr->next;
    delete curr;
}

// ========== GroupIndex ==========

GroupIndex::GroupIndex() {
    for (int i = 0; i < NUM_GROUPS; i++)
        groups[i] = nullptr;
}

// O(n): free every chain node
GroupIndex::~GroupIndex() {
    for (int i = 0; i < NUM_GROUPS; i++)
        freeChain(groups[i]);
}

// O(1): "O-" -> 0 ... "AB+" -> 7, or -1 if not a blood group
int GroupIndex::groupIndex(const string& group) {
    const string NAMES[NUM_GROUPS] = {"O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+"};
    for (int i = 0; i < NUM_GROUPS; i++)
        if (NAMES[i] == group)
            return i;
    return -1;
}

// O(1): add the donor at the front of its blood group's chain
void GroupIndex::add(DonorNode* d) {
    int index = groupIndex(d->data.bloodGroup);
    if (index == -1)
        return;
    HashNode* newNode = new HashNode;
    newNode->key = d->data.id;
    newNode->donor = d;
    newNode->next = groups[index];
    groups[index] = newNode;
}

// O(k), k = donors in that group: unlink this donor from its group's chain
void GroupIndex::remove(DonorNode* d) {
    int index = groupIndex(d->data.bloodGroup);
    if (index == -1)
        return;

    HashNode* curr = groups[index];
    HashNode* prev = nullptr;
    while (curr != nullptr && curr->donor != d) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr)
        return;

    if (prev == nullptr)
        groups[index] = curr->next;
    else
        prev->next = curr->next;
    delete curr;
}

// O(1): the chain of all donors in a blood group
HashNode* GroupIndex::getGroup(const string& group) const {
    int index = groupIndex(group);
    if (index == -1)
        return nullptr;
    return groups[index];
}