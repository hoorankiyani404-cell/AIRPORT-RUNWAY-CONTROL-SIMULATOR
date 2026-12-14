#include "Airport.h"

void Airport::assign() { Flight* f=emergency.front();Queue* q=&emergency;if(!f){q=landingTurn?&landing:&takeoff;if(!q->front())q=landingTurn?&takeoff:&landing;f=q->front();}if(!f)throw std::runtime_error("No flights waiting.");auto r=runways.available();if(!r)throw std::runtime_error("All runways are occupied.");q->pop();if(q!=&emergency)landingTurn=(q==&takeoff);r->flight=f;f->runway=r->name;f->status="Assigned";operations.push(f->id+" assigned to "+r->name);}
