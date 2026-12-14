#include "FlightList.h"

Flight* Registry::find(const std::string& id) { for(auto p=head;p;p=p->next)if(p->data.id==id)return &p->data;return nullptr;}
