#include "Airport.h"

void Airport::removeWaiting(Flight* f) { landing.remove(f);takeoff.remove(f);emergency.remove(f);}
