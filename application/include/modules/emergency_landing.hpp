
#ifndef EMERGENCY_DISPATCH
#define EMERGENCY_DISPATCH

#include "../data_structures/flight_linked_list.hpp"
#include "../data_structures/normal_queue.hpp"
#include "../data_structures/emergency_heap.hpp"

class EmergencyLanding
{
private:
    Queue<Flight*> normalQueue;
    MinHeap<HeapNode> emergencyHeap;

public:
    EmergencyLanding();

    // Normal Queue operations
    void enqueueNormal(Flight* flight);
    Flight* dequeueNormal();
    Flight* frontNormal() const;
    bool isEmptyNormal() const;
    void displayNormalQueue() const;

    // Emergency Min-Heap operations
    void insertEmergency(Flight* flight);
    Flight* extractMin();
    Flight* peekMin() const;
    bool isEmptyHeap() const;
    void displayHeap() const;

    // Rebuild landing structures after priority changes.
    void refreshEmergencyPriorities();

    // Remove a flight from both pending landing structures.
    // Does NOT delete the Flight object.
    bool removePendingFlight(Flight* flight);

    int getEmergencyCount() const;
    int getNormalCount() const;
    void clear();

    // Select the next flight for landing.
    Flight* processNextLanding();
};

#endif
