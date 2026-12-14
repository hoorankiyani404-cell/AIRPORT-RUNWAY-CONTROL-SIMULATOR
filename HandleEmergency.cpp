#include "Airport.h"

void Airport::declareEmergency(const std::string& id, int priority) {
    Flight* flight = waiting(id);

    if (priority < 1 || priority > 3) {
        throw std::runtime_error("Invalid priority.");
    }

    const bool priorityWasAlreadySet = flight->emergency;

    // Remove every occurrence before re-adding the flight.
    while (landing.remove(flight)) {
    }

    while (takeoff.remove(flight)) {
    }

    while (emergency.remove(flight)) {
    }

    flight->emergency = true;
    emergency.push(flight, priority);

    const std::string logMessage =
        priorityWasAlreadySet
            ? id + " emergency priority updated to "
            : id + " emergency priority ";

    operations.push(logMessage + std::to_string(priority));
}