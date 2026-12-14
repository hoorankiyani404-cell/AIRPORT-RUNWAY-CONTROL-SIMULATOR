#pragma once
#include "Flight.h"
class Stack {
 struct Node{std::string value;Node* next;};Node* top=nullptr;
public:
    ~Stack();
    void push(std::string s);
    std::vector<std::string> all() const;
};
