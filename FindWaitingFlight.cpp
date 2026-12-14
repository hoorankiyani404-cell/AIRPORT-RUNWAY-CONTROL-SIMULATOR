#include "Airport.h"

Flight* Airport::waiting(const std::string& id) { auto f=flights.find(id);if(!f||f->status!="Waiting")throw std::runtime_error("Select a waiting flight.");return f;}
