#pragma once
#include "Config.h"
#include "Request.h"

// Owner: Member 2

// Emergency requests: queue with a circular array
class EmergencyQueue {
    Request arr[EMERGENCY_CAPACITY];
    int front, rear, cnt;                // front = 0, rear = -1, cnt = 0 at start
public:
    EmergencyQueue();
    bool isEmpty() const;
    bool isFull() const;
    void enqueue(const Request& r);      // rear = (rear + 1) % EMERGENCY_CAPACITY
    Request dequeue();                   // front = (front + 1) % EMERGENCY_CAPACITY
    Request peek() const;
    void display() const;
    int size() const;
    int copyTo(Request out[], int max) const; 
};

// Normal requests: queue with a linked list
struct QNode {
    Request data;
    QNode* next;
};

class NormalQueue {
    QNode* front;
    QNode* rear;
public:
    NormalQueue();
    ~NormalQueue();
    NormalQueue(const NormalQueue&) = delete;
    NormalQueue& operator=(const NormalQueue&) = delete;

    bool isEmpty() const;
    void enqueue(const Request& r);      // empty -> front = rear = new node
    Request dequeue();                   // last item -> rear = nullptr too
    bool cancel(int requestId);          // remove from anywhere, fix rear if last
    void display() const;
    int size() const;
    int copyTo(Request out[], int max) const;
};

// Ties the two queues together
class RequestManager {
    EmergencyQueue emergency;
    NormalQueue normal;
    int nextId;
public:
    RequestManager();
    int postRequest(Request r);          // gives it an ID, picks the queue, returns the ID
    bool processNext(Request& out);      // emergency queue first; false if both are empty
    bool cancelRequest(int requestId);
    void markFulfilled(Request& r);
    void displayAll() const;
    int pendingCount() const;                        // requests in both queues
    int getPending(Request out[], int max) const;    // emergency first, then normal
    void restore(const Request& r); 
};
