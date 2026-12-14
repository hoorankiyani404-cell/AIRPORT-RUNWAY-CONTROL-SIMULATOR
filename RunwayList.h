#pragma once
#include "Flight.h"
struct Runway {std::string name; Flight* flight=nullptr; Runway* next=nullptr;};
class Runways {
 Runway* head=nullptr; Runway* cursor=nullptr;
public:
    Runways();
    ~Runways();
    Runway* available();
    std::vector<Runway*> all() const;
};
