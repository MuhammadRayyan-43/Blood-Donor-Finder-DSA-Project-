
#include "Stacks.h"
#include <iostream>
using namespace std;

// ---------- HistoryStack ----------

HistoryStack::HistoryStack() : top(nullptr) {}

HistoryStack::HistoryStack(const HistoryStack& other) : top(nullptr) {
    HistoryNode* temp=other.top;
    HistoryNode* last=nullptr;

    while(temp!=nullptr) {
        HistoryNode* newNode=new HistoryNode;
        newNode->data=temp->data;
        newNode->next=nullptr;

        if(top==nullptr) {
            top=newNode;
        }
        else {
            last->next=newNode;
        }

        last=newNode;
        temp=temp->next;
    }
}

HistoryStack& HistoryStack::operator=(const HistoryStack& other) {
    if(this!=&other) {
        clear();

        HistoryNode* temp=other.top;
        HistoryNode* last=nullptr;

        while(temp!=nullptr) {
            HistoryNode* newNode=new HistoryNode;
            newNode->data=temp->data;
            newNode->next=nullptr;

            if(top==nullptr) {
                top=newNode;
            }
            else {
                last->next=newNode;
            }

            last=newNode;
            temp=temp->next;
        }
    }
    return *this;
}

HistoryStack::~HistoryStack() {
    clear();
}

bool HistoryStack::isEmpty() const {
    return top==nullptr;
}

void HistoryStack::push(Donation d) {
    HistoryNode* newNode=new HistoryNode;
    newNode->data=d;
    newNode->next=top;
    top=newNode;
}

Donation HistoryStack::peek() const {
    if(isEmpty()) {
        cout<<"Stack is empty"<<endl;
        return Donation();
    }

    return top->data;
}

void HistoryStack::displayAll() const {
    if(isEmpty()) {
        cout<<"No donations found"<<endl;
        return;
    }

    HistoryNode* temp=top;

    while(temp!=nullptr) {
        cout<<"Hospital ID: "<<temp->data.hospitalId<<endl;
        cout<<"Units: "<<temp->data.units<<endl;
        cout<<"-------------------"<<endl;
        temp=temp->next;
    }
}

int HistoryStack::totalDonations() const {
    int count=0;
    HistoryNode* temp=top;

    while(temp!=nullptr) {
        count++;
        temp=temp->next;
    }

    return count;
}

int HistoryStack::totalUnits() const {
    int total=0;
    HistoryNode* temp=top;

    while(temp!=nullptr) {
        total+=temp->data.units;
        temp=temp->next;
    }

    return total;
}

HistoryNode* HistoryStack::getTop() const {
    return top;
}

void HistoryStack::clear() {
    while(top!=nullptr) {
        HistoryNode* temp=top;
        top=top->next;
        delete temp;
    }
}

// ---------- UndoStack ----------

UndoStack::UndoStack() : top(-1) {}

bool UndoStack::isEmpty() const {
    return top==-1;
}

bool UndoStack::isFull() const {
    return top==UNDO_CAPACITY-1;
}

void UndoStack::push(Action a) {
    if(isFull()) {
        cout<<"Undo stack is full"<<endl;
        return;
    }

    arr[++top]=a;
}

Action UndoStack::pop() {
    if(isEmpty()) {
        cout<<"Undo stack is empty"<<endl;
        return Action();
    }

    return arr[top--];
}

Action UndoStack::peek() const {
    if(isEmpty()) {
        cout<<"Undo stack is empty"<<endl;
        return Action();
    }

    return arr[top];
}
