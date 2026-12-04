
#pragma once

#include "../models/flight.hpp"
#include "../data_structures/bst_flight.hpp"
#include <string>
using namespace std;

class FlightManifest {
private:

    BSTflight flightTree;

public:

    // Inserts a flight into the manifest.
    bool insert(Flight* flight);

    // Removes a flight from the manifest by callsign.
    bool remove(const string& callsign);

    // Searches for a flight by callsign.
    Flight* search(const string& callsign) const;

    // Displays flights alphabetically.
    void inorderTraversal() const;

    // Returns the height of the BST.
    int height() const;

    // Destroys the BST.
    void destroyTree();
};
