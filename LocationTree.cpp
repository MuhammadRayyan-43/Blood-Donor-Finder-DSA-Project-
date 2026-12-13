#include "LocationTree.h"
#include <iostream>
using namespace std;

LocationTree::LocationTree() {
    root = new TNode{"Pakistan", 0, nullptr, nullptr};
}

LocationTree::~LocationTree() { destroy(root); }

TNode* LocationTree::findNode(TNode* node, const string& name) const {
    // TODO (Member 3)
    return nullptr;
}

TNode* LocationTree::findOrAddChild(TNode* parent, const string& name) {
    // TODO (Member 3)
    return nullptr;
}

int LocationTree::countDonors(TNode* node) const {
    // TODO (Member 3)
    return 0;
}

void LocationTree::printTree(TNode* node, int depth) const {
    // TODO (Member 3)
}

void LocationTree::destroy(TNode* node) {
    // TODO (Member 3): delete children and siblings first, then the node
}

void LocationTree::addCity(const string& province, const string& city) {
    // TODO (Member 3)
}

void LocationTree::addDonor(const string& city, const string& area) {
    // TODO (Member 3)
}

void LocationTree::removeDonor(const string& city, const string& area) {
    // TODO (Member 3)
}

int LocationTree::donorsIn(const string& placeName) const {
    // TODO (Member 3)
    return 0;
}

void LocationTree::display() const {
    // TODO (Member 3)
}
