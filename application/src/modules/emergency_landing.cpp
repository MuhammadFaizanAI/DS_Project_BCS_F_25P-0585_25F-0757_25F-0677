
#include "../../include/modules/emergency_landing.hpp"

EmergencyLanding::EmergencyLanding()
    : emergencyHeap(1000)
{
}

// --------------------------------------------------
// NORMAL QUEUE OPERATIONS
// --------------------------------------------------

void EmergencyLanding::enqueueNormal(Flight* flight)
{
    if (flight == nullptr)
        return;

    normalQueue.enqueue(flight);
}

Flight* EmergencyLanding::dequeueNormal()
{
    return normalQueue.dequeue();
}

Flight* EmergencyLanding::frontNormal() const
{
    return normalQueue.front();
}

bool EmergencyLanding::isEmptyNormal() const
{
    return normalQueue.isEmpty();
}

void EmergencyLanding::displayNormalQueue() const
{
    normalQueue.display();
}

// --------------------------------------------------
// EMERGENCY HEAP OPERATIONS
// --------------------------------------------------

void EmergencyLanding::insertEmergency(Flight* flight)
{
    if (flight == nullptr)
        return;

    HeapNode node(flight);
    emergencyHeap.insert(node);
}

Flight* EmergencyLanding::extractMin()
{
    if (emergencyHeap.isEmpty())
        return nullptr;

    HeapNode minNode = emergencyHeap.extractMin();

    return minNode.flight;
}

Flight* EmergencyLanding::peekMin() const
{
    if (emergencyHeap.isEmpty())
        return nullptr;

    HeapNode minNode = emergencyHeap.peekMin();

    return minNode.flight;
}

bool EmergencyLanding::isEmptyHeap() const
{
    return emergencyHeap.isEmpty();
}

void EmergencyLanding::displayHeap() const
{
    emergencyHeap.display();
}

// --------------------------------------------------
// REFRESH PRIORITIES
// --------------------------------------------------

void EmergencyLanding::refreshEmergencyPriorities()
{
    int totalFlights =
        emergencyHeap.size() + normalQueue.size();

    if (totalFlights == 0)
        return;

    Flight** allFlights = new Flight*[totalFlights];

    int count = 0;

    // Extract every emergency flight.
    while (!emergencyHeap.isEmpty())
    {
        Flight* flight = extractMin();

        if (flight != nullptr)
            allFlights[count++] = flight;
    }

    // Extract every normal flight.
    while (!normalQueue.isEmpty())
    {
        Flight* flight = dequeueNormal();

        if (flight != nullptr)
            allFlights[count++] = flight;
    }

    // Reinsert according to the current priority.
    for (int i = 0; i < count; i++)
    {
        if (allFlights[i]->priorityLevel == 9)
            enqueueNormal(allFlights[i]);
        else
            insertEmergency(allFlights[i]);
    }

    delete[] allFlights;
}

// --------------------------------------------------
// REMOVE A PENDING FLIGHT
// --------------------------------------------------

bool EmergencyLanding::removePendingFlight(Flight* target)
{
    if (target == nullptr)
        return false;

    int totalFlights =
        emergencyHeap.size() + normalQueue.size();

    if (totalFlights == 0)
        return false;

    Flight** allFlights = new Flight*[totalFlights];

    int count = 0;
    bool removed = false;

    // Extract emergency flights.
    while (!emergencyHeap.isEmpty())
    {
        Flight* flight = extractMin();

        if (flight == nullptr)
            continue;

        if (flight == target)
        {
            removed = true;
        }
        else
        {
            allFlights[count++] = flight;
        }
    }

    // Extract normal flights.
    while (!normalQueue.isEmpty())
    {
        Flight* flight = dequeueNormal();

        if (flight == nullptr)
            continue;

        if (flight == target)
        {
            removed = true;
        }
        else
        {
            allFlights[count++] = flight;
        }
    }

    // Restore every flight except the target.
    for (int i = 0; i < count; i++)
    {
        if (allFlights[i]->priorityLevel == 9)
            enqueueNormal(allFlights[i]);
        else
            insertEmergency(allFlights[i]);
    }

    delete[] allFlights;

    return removed;
}

// --------------------------------------------------
// COUNTS AND CLEAR
// --------------------------------------------------

int EmergencyLanding::getEmergencyCount() const
{
    return emergencyHeap.size();
}

int EmergencyLanding::getNormalCount() const
{
    return normalQueue.size();
}

void EmergencyLanding::clear()
{
    normalQueue.clear();
    emergencyHeap.clear();
}

// --------------------------------------------------
// PROCESS NEXT LANDING
// --------------------------------------------------

Flight* EmergencyLanding::processNextLanding()
{
    // Process normal flights first.
    if (!normalQueue.isEmpty())
        return dequeueNormal();

    // Process emergency flights if normal queue is empty.
    if (!emergencyHeap.isEmpty())
        return extractMin();

    return nullptr;
}
