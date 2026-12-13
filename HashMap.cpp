#include "HashMap.h"
using namespace std;

// ---------- DonorHashMap ----------
DonorHashMap::DonorHashMap() {
    for (int i = 0; i < HASH_SIZE; i++) table[i] = nullptr;
}

DonorHashMap::~DonorHashMap() {
    // TODO (Member 1): delete every HashNode (not the donors)
}

int DonorHashMap::hashFunction(const string& key) const {
    // TODO (Member 1): e.g. h = h * 31 + c for each char, then % HASH_SIZE
    return 0;
}

void DonorHashMap::insert(const string& key, DonorNode* donor) {
    // TODO (Member 1)
}

DonorNode* DonorHashMap::search(const string& key) const {
    // TODO (Member 1)
    return nullptr;
}

void DonorHashMap::remove(const string& key) {
    // TODO (Member 1)
}

// ---------- GroupIndex ----------
GroupIndex::GroupIndex() {
    for (int i = 0; i < NUM_GROUPS; i++) groups[i] = nullptr;
}

GroupIndex::~GroupIndex() {
    // TODO (Member 1): delete every HashNode (not the donors)
}

int GroupIndex::groupIndex(const string& group) {
    // TODO (Member 1)
    return -1;
}

void GroupIndex::add(DonorNode* d) {
    // TODO (Member 1)
}

void GroupIndex::remove(DonorNode* d) {
    // TODO (Member 1)
}

HashNode* GroupIndex::getGroup(const string& group) const {
    // TODO (Member 1)
    return nullptr;
}
