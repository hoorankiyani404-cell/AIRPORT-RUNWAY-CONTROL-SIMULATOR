#include "FlightHistory.h"

History::~History() { while(head){auto p=head;head=head->next;delete p;}}

void History::add(const Flight& f) { auto p=new Node{f,tail,nullptr};if(tail)tail->next=p;else head=p;tail=current=p;}

const Flight* History::selected() const { return current?&current->data:nullptr;}

void History::previous() { if(current&&current->prev)current=current->prev;}

void History::next() { if(current&&current->next)current=current->next;}

std::vector<Flight> History::all() const { std::vector<Flight> v;for(auto p=head;p;p=p->next)v.push_back(p->data);return v;}
