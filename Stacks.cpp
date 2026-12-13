#include "Stacks.h"
#include <iostream>
using namespace std;

// ---------- HistoryStack ----------
HistoryStack::HistoryStack() : top(nullptr) {}

HistoryStack::HistoryStack(const HistoryStack& other) : top(nullptr) {
    // TODO (Member 4): deep copy other's nodes, keeping the same order
}

HistoryStack& HistoryStack::operator=(const HistoryStack& other) {
    if (this != &other) {
        clear();
        // TODO (Member 4): deep copy other's nodes, keeping the same order
    }
    return *this;
}

HistoryStack::~HistoryStack() { clear(); }

bool HistoryStack::isEmpty() const { return top == nullptr; }

void HistoryStack::push(Donation d) {
    // TODO (Member 4)
}

Donation HistoryStack::peek() const {
    // TODO (Member 4): handle empty stack
    return Donation();
}

void HistoryStack::displayAll() const {
    // TODO (Member 4)
}

int HistoryStack::totalDonations() const {
    // TODO (Member 4)
    return 0;
}

int HistoryStack::totalUnits() const {
    // TODO (Member 4)
    return 0;
}

HistoryNode* HistoryStack::getTop() const { return top; }

void HistoryStack::clear() {
    // TODO (Member 4): delete every node, then top = nullptr
}

// ---------- UndoStack ----------
UndoStack::UndoStack() : top(-1) {}

bool UndoStack::isEmpty() const { return top == -1; }
bool UndoStack::isFull() const  { return top == UNDO_CAPACITY - 1; }

void UndoStack::push(Action a) {
    // TODO (Member 4): full -> message; else arr[++top] = a
}

Action UndoStack::pop() {
    // TODO (Member 4): empty -> message; else return arr[top--]
    return Action();
}

Action UndoStack::peek() const {
    // TODO (Member 4)
    return Action();
}
