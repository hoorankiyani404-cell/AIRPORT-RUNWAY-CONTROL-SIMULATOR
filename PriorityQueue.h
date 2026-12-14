#pragma once
#include "FlightQueue.h"
class PriorityQueue : public Queue {
public:
    void push(Flight* f, int priority);
};
