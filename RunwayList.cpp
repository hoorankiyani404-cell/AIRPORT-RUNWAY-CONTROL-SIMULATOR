#include "RunwayList.h"

Runways::Runways() { auto a=new Runway{"RWY-01"};auto b=new Runway{"RWY-02"};auto c=new Runway{"RWY-03"};a->next=b;b->next=c;c->next=a;head=cursor=a;}

Runways::~Runways() { auto p=head->next;while(p!=head){auto q=p;p=p->next;delete q;}delete head;}

Runway* Runways::available() { auto p=cursor;do{if(!p->flight){cursor=p->next;return p;}p=p->next;}while(p!=cursor);return nullptr;}

