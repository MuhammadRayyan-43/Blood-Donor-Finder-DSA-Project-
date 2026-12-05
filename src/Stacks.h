#pragma once
#include <string>
#include "Config.h"
#include "Date.h"

// Owner: Member 4
// Two stacks: HistoryStack (linked list) and UndoStack (array).

class Donor;   // forward declaration (Donor.h includes this file)

// ---------- HistoryStack: stack with a linked list ----------
struct Donation {
    Date date;
    std::string hospitalId;
    int units = 0;
};

struct HistoryNode {
    Donation data;
    HistoryNode* next;
};

class HistoryStack {
    HistoryNode* top;                    // most recent donation
public:
    HistoryStack();
    // Donor objects get copied (e.g. into arrays for sorting), so the
    // stack must make its OWN copy of the nodes, never share them.
    HistoryStack(const HistoryStack& other);
    HistoryStack& operator=(const HistoryStack& other);
    ~HistoryStack();

    bool isEmpty() const;
    void push(Donation d);               // O(1): new node at the head
    Donation peek() const;               // O(1): most recent donation
    void displayAll() const;             // O(h): newest first
    int totalDonations() const;          // O(h)
    int totalUnits() const;              // O(h)
    HistoryNode* getTop() const;         // FileManager walks it to save
    void clear();                        // delete every node
};

// ---------- UndoStack: stack with an array ----------
enum ActionType { ADD_DONOR, DELETE_DONOR, POST_REQUEST, CANCEL_REQUEST };

struct Action {
    ActionType type = ADD_DONOR;
    Donor* donorCopy = nullptr;          // DELETE_DONOR: heap copy to restore
    std::string donorId;                 // ADD_DONOR: which donor to remove again
    int requestId = -1;                  // request actions
};

class UndoStack {
    Action arr[UNDO_CAPACITY];
    int top;                             // -1 = empty
public:
    UndoStack();
    bool isEmpty() const;
    bool isFull() const;
    void push(Action a);                 // O(1)
    Action pop();                        // O(1)
    Action peek() const;                 // O(1)
};
