#include "Airport.h"

void Airport::cancel(const std::string& id) { auto f=waiting(id);removeWaiting(f);f->status="Cancelled";operations.push(id+" cancelled");}
