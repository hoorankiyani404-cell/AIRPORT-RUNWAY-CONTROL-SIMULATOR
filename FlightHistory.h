#pragma once
#include "Flight.h"
class History {
 struct Node {Flight data;Node *prev=nullptr,*next=nullptr;};Node *head=nullptr,*tail=nullptr,*current=nullptr;
public:
    ~History();
    void add(const Flight& f);
    const Flight* selected() const;
    void previous();
    void next();
    std::vector<Flight> all() const;
};
