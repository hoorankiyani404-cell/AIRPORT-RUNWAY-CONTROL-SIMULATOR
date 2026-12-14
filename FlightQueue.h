#pragma once
#include "Flight.h"
class Queue {
 struct Node {Flight* f; int priority; Node* next=nullptr;}; Node *head=nullptr,*tail=nullptr;
public:
    ~Queue();
    void push(Flight* f,int priority=0);
    Flight* front() const;
    Flight* pop();
    bool remove(Flight* f);
    std::vector<Flight*> all() const;
};
