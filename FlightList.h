#pragma once
#include "Flight.h"
class Registry
{
 struct Node { Flight data; Node* next=nullptr; };
 Node *head=nullptr,*tail=nullptr;
public:
    ~Registry();
    Flight* find(const std::string& id);
    Flight* add(Flight f);
    std::vector<Flight*> all() const;
};
