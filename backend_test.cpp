#include "Airport.h"
#include <cassert>
#include <iostream>
int main(){Airport a;
    a.add("A","PIA","Landing");a.add("B","Airblue","Takeoff");a.add("C","Qatar","Landing");
    a.add("D","Emirates","Takeoff");a.declareEmergency("C",2);a.declareEmergency("D",3);
    a.assign();assert(a.flights.find("D")->runway=="RWY-01");a.assign();assert(a.flights.find("C")->runway=="RWY-02");
    a.assign();assert(a.flights.find("A")->runway=="RWY-03");try{a.assign();assert(false);}catch(const std::runtime_error&){}a.complete("D");
    a.assign();assert(a.flights.find("B")->runway=="RWY-01");a.complete("B");a.history.previous();assert(a.history.selected()->id=="D");
    a.history.next();assert(a.history.selected()->id=="B");a.add("E","PIA","Landing");a.cancel("E");assert(a.landing.all().empty());
    assert(a.operations.all().front()=="E cancelled");
    try{a.add("A","PIA","Landing");assert(false);}catch(const std::runtime_error&){}std::cout<<"Backend tests passed\n";}
