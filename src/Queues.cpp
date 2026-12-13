#include "Queues.h"
#include <iostream>
using namespace std;


static void printRequest(const Request& r) {
    cout << "ID: " << r.requestId
         << " | Hospital: " << r.hospitalId
         << " | Blood: " << r.bloodGroup
         << " | City: " << r.city
         << " | Units: " << r.unitsReceived << "/" << r.unitsNeeded
         << " | Status: " << r.status
         << (r.emergency ? " | EMERGENCY" : "") << "\n";
}


EmergencyQueue::EmergencyQueue() : front(0), rear(-1), cnt(0) {}
bool EmergencyQueue::isEmpty() const { return cnt == 0; }
bool EmergencyQueue::isFull() const  { return cnt == EMERGENCY_CAPACITY; }

void EmergencyQueue::enqueue(const Request& r) {
    if (isFull()) {
        cout << "Emergency queue is full.\n";
        return;
    }
    rear = (rear + 1) % EMERGENCY_CAPACITY;
    arr[rear] = r;
    cnt++;
}

Request EmergencyQueue::dequeue() {
    if (isEmpty()) return Request();
    Request r = arr[front];
    front = (front + 1) % EMERGENCY_CAPACITY;
    cnt--;
    return r;
}

Request EmergencyQueue::peek() const {
    if (isEmpty()) return Request();
    return arr[front];
}

void EmergencyQueue::display() const {
    cout << "\n--- Emergency Queue ---\n";
    if (isEmpty()) {
        cout << "(empty)\n";
        return;
    }
    for (int i = 0; i < cnt; i++)
        printRequest(arr[(front + i) % EMERGENCY_CAPACITY]);
}


NormalQueue::NormalQueue() : front(nullptr), rear(nullptr) {}

NormalQueue::~NormalQueue() {
    while (front != nullptr) {
        QNode* nxt = front->next;
        delete front;
        front = nxt;
    }
    rear = nullptr;
}

bool NormalQueue::isEmpty() const { return front == nullptr; }

void NormalQueue::enqueue(const Request& r) {
    QNode* node = new QNode{r, nullptr};
    if (rear == nullptr) {         
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
}

Request NormalQueue::dequeue() {
    if (isEmpty()) return Request();
    QNode* node = front;
    Request r = node->data;
    front = front->next;
    if (front == nullptr) rear = nullptr;   
    delete node;
    return r;
}

bool NormalQueue::cancel(int requestId) {
    QNode* cur = front;
    QNode* prev = nullptr;
    while (cur != nullptr) {
        if (cur->data.requestId == requestId) {
            if (prev == nullptr) front = cur->next;   
            else prev->next = cur->next;
            if (cur == rear) rear = prev;            
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void NormalQueue::display() const {
    cout << "\n--- Normal Queue ---\n";
    if (isEmpty()) {
        cout << "(empty)\n";
        return;
    }
    for (QNode* cur = front; cur != nullptr; cur = cur->next)
        printRequest(cur->data);
}


RequestManager::RequestManager() : nextId(1) {}

int RequestManager::postRequest(Request r) {
    if (r.emergency && emergency.isFull()) {
        cout << "Emergency queue is full. Request not posted.\n";
        return -1;
    }
    r.requestId = nextId++;
    r.status = "pending";
    if (r.emergency) emergency.enqueue(r);
    else             normal.enqueue(r);
    return r.requestId;
}

bool RequestManager::processNext(Request& out) {
    if (!emergency.isEmpty()) {
        out = emergency.dequeue();
        return true;
    }
    if (!normal.isEmpty()) {
        out = normal.dequeue();
        return true;
    }
    return false;
}

bool RequestManager::cancelRequest(int requestId) {
    return normal.cancel(requestId);
}

void RequestManager::markFulfilled(Request& r) {
    r.status = "fulfilled";
    r.unitsReceived = r.unitsNeeded;
}

void RequestManager::displayAll() const {
    emergency.display();
    normal.display();
}