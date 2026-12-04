

#pragma once

#include "../models/flight.hpp"
#include <iostream>
#include <string>
using namespace std;

class FlightHashTable
{
private:
    static const int TABLE_SIZE = 101;

    struct Entry
    {
        string key;
        Flight *flight;
        bool deleted;

        Entry()
        {
            flight = nullptr;
            deleted = false;
        }
    };

    Entry table[TABLE_SIZE];

    int count;
    int collisionCount;
    int longestProbeChain;

    int hashFunction(const string &key) const
    {
        int hash = 0;

        for (size_t i = 0; i < key.length(); i++)
            hash = (hash * 31 + static_cast<unsigned char>(key[i])) % TABLE_SIZE;

        return (hash % TABLE_SIZE + TABLE_SIZE) % TABLE_SIZE;
    }

public:
    FlightHashTable(){
        count = 0;
        collisionCount = 0;
        longestProbeChain = 0;
    }

    bool insert(const string &callsign, Flight *flight)
    {

        if (flight == nullptr || callsign.empty() || count == TABLE_SIZE)
            return false;

        int index = hashFunction(callsign);
        int probes = 0;
        int deletedIndex = -1;

        for (int i = 0; i < TABLE_SIZE; i++)
        {

            int position = (index + i) % TABLE_SIZE;
            Entry &entry = table[position];

            if (entry.flight != nullptr && !entry.deleted && entry.key == callsign)
            {
                return false;
            }

            if (entry.flight == nullptr && !entry.deleted)
            {
                int targetPos = (deletedIndex != -1) ? deletedIndex : position;
                Entry &target = table[targetPos];
                target.flight = flight;
                target.key = callsign;
                target.deleted = false;
                count++;

                longestProbeChain =
                    (probes > longestProbeChain)
                        ? probes
                        : longestProbeChain;
                return true;
            }

            if (entry.deleted && deletedIndex == -1)
            {
                deletedIndex = position;
            }

            probes++;
            collisionCount++;
        }

        if (deletedIndex != -1)
        {
            Entry &entry = table[deletedIndex];
            entry.flight = flight;
            entry.key = callsign;
            entry.deleted = false;
            count++;

            longestProbeChain =
                (probes > longestProbeChain)
                    ? probes
                    : longestProbeChain;
            return true;
        }

        return false;
    }

    Flight *find(const string &callsign) const
    {
        int index = hashFunction(callsign);

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            int position = (index + i) % TABLE_SIZE;
            const Entry &entry = table[position];

            if (entry.flight == nullptr && !entry.deleted)
                return nullptr;

            if (!entry.deleted && entry.key == callsign)
                return entry.flight;
        }

        return nullptr;
    }

    bool remove(const string &callsign)
    {
        int index = hashFunction(callsign);

        for (int i = 0; i < TABLE_SIZE; i++)
        {
            int position = (index + i) % TABLE_SIZE;
            Entry &entry = table[position];

            if (entry.flight == nullptr && !entry.deleted)
                return false;

            if (!entry.deleted && entry.key == callsign)
            {
                entry.flight = nullptr;
                entry.key.clear();
                entry.deleted = true;
                count--;
                return true;
            }
        }

        return false;
    }

    void clear()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            table[i].key.clear();
            table[i].flight = nullptr;
            table[i].deleted = false;
        }
        count = 0;
        collisionCount = 0;
        longestProbeChain = 0;
    }

    void displayStats() const
    {
        cout << "\nHash Table Statistics";
        cout << "\nCapacity: " << TABLE_SIZE;
        cout << "\nEntries: " << count;
        cout << "\nLoad factor: "
             << static_cast<double>(count) / TABLE_SIZE;
        cout << "\nCollisions: " << collisionCount;
        cout << "\nLongest probe chain: " << longestProbeChain;
        cout << '\n';
    }
};
