#include "Queues.h"
#include <iostream>
using namespace std;

// ---------- EmergencyQueue ----------
EmergencyQueue::EmergencyQueue() : front(0), rear(-1), cnt(0) {}
bool EmergencyQueue::isEmpty() const { return cnt == 0; }
bool EmergencyQueue::isFull() const  { return cnt == EMERGENCY_CAPACITY; }

void EmergencyQueue::enqueue(const Request& r) {
    // TODO (Member 2)
}

Request EmergencyQueue::dequeue() {
    // TODO (Member 2)
    return Request();
}

Request EmergencyQueue::peek() const {
    // TODO (Member 2)
    return Request();
}

void EmergencyQueue::display() const {
    // TODO (Member 2)
}

// ---------- NormalQueue ----------
NormalQueue::NormalQueue() : front(nullptr), rear(nullptr) {}

NormalQueue::~NormalQueue() {
    // TODO (Member 2): delete every node
}

bool NormalQueue::isEmpty() const { return front == nullptr; }

void NormalQueue::enqueue(const Request& r) {
    // TODO (Member 2)
}

Request NormalQueue::dequeue() {
    // TODO (Member 2)
    return Request();
}

bool NormalQueue::cancel(int requestId) {
    // TODO (Member 2)
    return false;
}

void NormalQueue::display() const {
    // TODO (Member 2)
}

// ---------- RequestManager ----------
RequestManager::RequestManager() : nextId(1) {}

int RequestManager::postRequest(Request r) {
    // TODO (Member 2)
    return -1;
}

bool RequestManager::processNext(Request& out) {
    // TODO (Member 2)
    return false;
}

bool RequestManager::cancelRequest(int requestId) {
    // TODO (Member 2)
    return false;
}

void RequestManager::markFulfilled(Request& r) {
    // TODO (Member 2)
}

void RequestManager::displayAll() const {
    // TODO (Member 2)
}
