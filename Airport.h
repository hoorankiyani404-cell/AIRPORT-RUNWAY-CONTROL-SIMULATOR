#pragma once
#include "Flight.h"
#include "FlightList.h"
#include "FlightQueue.h"
#include "RunwayList.h"
#include "FlightHistory.h"
#include "OperationStack.h"
#include "PriorityQueue.h"
class Airport {
 bool landingTurn=true;
    Flight* waiting(const std::string& id);
    void removeWaiting(Flight* f);
    void requestLanding(Flight* flight);
    void requestTakeoff(Flight* flight);
public:
 Registry flights;Queue landing,takeoff;PriorityQueue emergency;Runways runways;History history;Stack operations;
    void add(std::string id,std::string airline,std::string type);
    void declareEmergency(const std::string& id,int priority);
    void assign();
    void complete(const std::string& id);
    void cancel(const std::string& id);
};
