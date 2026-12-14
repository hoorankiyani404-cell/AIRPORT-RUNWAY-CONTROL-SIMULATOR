#include "Airport.h"
void Airport::requestTakeoff(Flight* flight) {
    takeoff.push(flight);
    operations.push(flight->id+" requested Takeoff");
}
