#include "Airport.h"

void Airport::add(std::string id,std::string airline,std::string type) { if(id.empty()||airline.empty())throw std::runtime_error("Flight ID and airline are required.");if(flights.find(id))throw std::runtime_error("Flight ID already exists.");if(type!="Landing"&&type!="Takeoff")throw std::runtime_error("Invalid operation.");auto f=flights.add({id,airline,type});if(type=="Landing") requestLanding(f); else requestTakeoff(f);}
