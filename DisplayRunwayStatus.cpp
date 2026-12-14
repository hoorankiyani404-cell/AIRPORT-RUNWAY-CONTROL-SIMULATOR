#include "RunwayList.h"

std::vector<Runway*> Runways::all() const { std::vector<Runway*> v;auto p=head;do{v.push_back(p);p=p->next;}while(p!=head);return v;}
