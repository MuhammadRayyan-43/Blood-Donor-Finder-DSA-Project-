
#include "LocationTree.h"
#include <iostream>
using namespace std;

LocationTree::LocationTree() {
    root=new TNode{"Pakistan",0,nullptr,nullptr};
}

LocationTree::~LocationTree() {
    destroy(root);
}

TNode* LocationTree::findNode(TNode* node,const string& name) const {
    if(node==nullptr)
        return nullptr;

    if(node->name==name)
        return node;

    TNode* found=findNode(node->child,name);

    if(found!=nullptr)
        return found;

    return findNode(node->sibling,name);
}

TNode* LocationTree::findOrAddChild(TNode* parent,const string& name) {
    if(parent==nullptr)
        return nullptr;

    TNode* temp=parent->child;

    while(temp!=nullptr) {
        if(temp->name==name)
            return temp;

        temp=temp->sibling;
    }

    TNode* newNode=new TNode{name,0,nullptr,nullptr};

    if(parent->child==nullptr) {
        parent->child=newNode;
    }
    else {
        temp=parent->child;

        while(temp->sibling!=nullptr)
            temp=temp->sibling;

        temp->sibling=newNode;
    }

    return newNode;
}

int LocationTree::countDonors(TNode* node) const {
    if (node == nullptr)
        return 0;
    int total = node->donorCount;
    for (TNode* c = node->child; c != nullptr; c = c->sibling)
        total += countDonors(c);
    return total;
}

void LocationTree::printTree(TNode* node,int depth) const {
    if(node==nullptr)
        return;

    for(int i=0;i<depth;i++)
        cout<<"  ";

    cout<<node->name<<" ("<<countDonors(node)<<")"<<endl;

    printTree(node->child,depth+1);
    printTree(node->sibling,depth);
}

void LocationTree::destroy(TNode* node) {
    if(node==nullptr)
        return;

    destroy(node->child);
    destroy(node->sibling);

    delete node;
}

void LocationTree::addCity(const string& province,const string& city) {
    TNode* provinceNode=findOrAddChild(root,province);

    findOrAddChild(provinceNode,city);
}

void LocationTree::addDonor(const string& city,const string& area) {
    TNode* cityNode=findNode(root,city);

    if(cityNode==nullptr) {
        cout<<"City not found"<<endl;
        return;
    }

    TNode* areaNode=findOrAddChild(cityNode,area);

    areaNode->donorCount++;
}

void LocationTree::removeDonor(const string& city,const string& area) {
    TNode* cityNode=findNode(root,city);

    if(cityNode==nullptr) {
        cout<<"City not found"<<endl;
        return;
    }

    TNode* areaNode=findNode(cityNode->child,area);

    if(areaNode==nullptr) {
        cout<<"Area not found"<<endl;
        return;
    }

    if(areaNode->donorCount>0)
        areaNode->donorCount--;
    else
        cout<<"No donors in this area"<<endl;
}

int LocationTree::donorsIn(const string& placeName) const {
    TNode* node=findNode(root,placeName);

    if(node==nullptr)
        return 0;

    return countDonors(node);
}

void LocationTree::display() const {
    printTree(root,0);
}
