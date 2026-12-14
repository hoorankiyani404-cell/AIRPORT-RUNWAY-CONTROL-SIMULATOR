#include "FlightList.h"

Registry::~Registry() { while(head){auto p=head;head=head->next;delete p;}}


Flight* Registry::add(Flight f) { auto p=new Node{std::move(f)};
    if(tail)tail->next=p;
    else head=p;
    tail=p;
    return &p->data;}

std::vector<Flight*> Registry::all() const { std::vector<Flight*> v;
    for(auto p=head;p;p=p->next)v.push_back(&p->data);return v;}
