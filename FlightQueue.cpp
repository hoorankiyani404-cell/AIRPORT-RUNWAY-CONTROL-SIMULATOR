#include "FlightQueue.h"

Queue::~Queue() { while(head)pop();}

void Queue::push(Flight* f,int priority) { auto p=new Node{f,priority};if(!head){head=tail=p;return;}if(priority>head->priority){p->next=head;head=p;return;}auto q=head;while(q->next&&q->next->priority>=priority)q=q->next;p->next=q->next;q->next=p;if(!p->next)tail=p;}

Flight* Queue::front() const { return head?head->f:nullptr;}

Flight* Queue::pop() { if(!head)return nullptr;auto p=head;auto f=p->f;head=p->next;if(!head)tail=nullptr;delete p;return f;}

bool Queue::remove(Flight* f) { Node* prev=nullptr;auto p=head;while(p&&p->f!=f){prev=p;p=p->next;}if(!p)return false;if(prev)prev->next=p->next;else head=p->next;if(tail==p)tail=prev;delete p;return true;}

std::vector<Flight*> Queue::all() const { std::vector<Flight*> v;for(auto p=head;p;p=p->next)v.push_back(p->f);return v;}
