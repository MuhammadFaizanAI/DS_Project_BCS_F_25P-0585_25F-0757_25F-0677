
#include "../../include/modules/emergency_landing.hpp"

EmergencyLanding::EmergencyLanding() : emergencyHeap(1000) {}

// --------------------------------------------------
// NORMAL QUEUE OPERATIONS
// --------------------------------------------------

void EmergencyLanding::enqueueNormal(Flight* f) {
    if (f == nullptr)
        return;

    normalQueue.enqueue(f);
}

Flight* EmergencyLanding::dequeueNormal() {
    return normalQueue.dequeue();
}

Flight* EmergencyLanding::frontNormal() const {
    return normalQueue.front();
}

bool EmergencyLanding::isEmptyNormal() const {
    return normalQueue.isEmpty();
}

void EmergencyLanding::displayNormalQueue() const {
    normalQueue.display();
}

// --------------------------------------------------
// EMERGENCY HEAP OPERATIONS
// --------------------------------------------------

void EmergencyLanding::insertEmergency(Flight* f) {
    if (f == nullptr)
        return;

    HeapNode node(f);
    emergencyHeap.insert(node);
}

Flight* EmergencyLanding::extractMin() {
    if (emergencyHeap.isEmpty())
        return nullptr;

    HeapNode minNode = emergencyHeap.extractMin();
    return minNode.flight;
}

Flight* EmergencyLanding::peekMin() const {
    if (emergencyHeap.isEmpty())
        return nullptr;

    HeapNode minNode = emergencyHeap.peekMin();
    return minNode.flight;
}

bool EmergencyLanding::isEmptyHeap() const {
    return emergencyHeap.isEmpty();
}

void EmergencyLanding::displayHeap() const {
    emergencyHeap.display();
}

// --------------------------------------------------
// REFRESH PRIORITIES AND MOVE FLIGHTS
// --------------------------------------------------

void EmergencyLanding::refreshEmergencyPriorities() {

    Flight* allFlights[1000];
    int count = 0;

    // First, extract all emergency flights.
    while (!emergencyHeap.isEmpty() && count < 1000) {

        Flight* flight = extractMin();

        if (flight != nullptr)
            allFlights[count++] = flight;
    }

    // Then, extract all normal flights.
    while (!normalQueue.isEmpty() && count < 1000) {

        Flight* flight = normalQueue.dequeue();

        if (flight != nullptr)
            allFlights[count++] = flight;
    }

    // Reinsert every flight according to its CURRENT priority.
    for (int i = 0; i < count; i++) {

        if (allFlights[i]->priorityLevel == 9) {
            enqueueNormal(allFlights[i]);
        }
        else {
            insertEmergency(allFlights[i]);
        }
    }
}

// --------------------------------------------------
// PROCESS NEXT LANDING
// --------------------------------------------------

Flight* EmergencyLanding::processNextLanding() {

    // Emergency flights always get dispatch priority.
    if (!emergencyHeap.isEmpty()) {
        return extractMin();
    }

    // Process normal flights only when no emergency exists.
    if (!normalQueue.isEmpty()) {
        return normalQueue.dequeue();
    }

    return nullptr;
}
