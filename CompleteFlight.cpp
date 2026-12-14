#include "Airport.h"

void Airport::complete(const std::string& id) { auto f=flights.find(id);if(!f||f->status!="Assigned")throw std::runtime_error("Select an assigned flight.");for(auto r:runways.all())if(r->flight==f)r->flight=nullptr;f->status="Completed";history.add(*f);operations.push(id+" completed "+f->type);}
