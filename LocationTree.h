#pragma once
#include <string>

// Owner: Member 3
// General tree: Pakistan -> province -> city -> area (first child / next sibling)
struct TNode {
    std::string name;
    int donorCount;      // donors registered directly here (areas)
    TNode* child;        // first child
    TNode* sibling;      // next child of the same parent
};

class LocationTree {
    TNode* root;                                          // "Pakistan"
    TNode* findNode(TNode* node, const std::string& name) const;   // recursive
    TNode* findOrAddChild(TNode* parent, const std::string& name);
    int countDonors(TNode* node) const;                   // recursive
    void printTree(TNode* node, int depth) const;         // recursive
    void destroy(TNode* node);                            // recursive, post-order
public:
    LocationTree();
    ~LocationTree();
    LocationTree(const LocationTree&) = delete;
    LocationTree& operator=(const LocationTree&) = delete;

    void addCity(const std::string& province, const std::string& city);
    void addDonor(const std::string& city, const std::string& area);
    void removeDonor(const std::string& city, const std::string& area);
    int donorsIn(const std::string& placeName) const;
    void display() const;
};
