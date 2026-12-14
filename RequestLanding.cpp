#include "Airport.h"
void Airport::requestLanding(Flight* flight) {
    landing.push(flight);
    operations.push(flight->id+" requested Landing");
}
