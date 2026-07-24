// Contains all logic for managing and searching the flight graph.

#include "AirlineSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

// Network Methods

// Adds a new flight (edge) to the graph.
void AirlineSystem::addFlight() {
    Flight newFlight;
    cout << "--- Add New Flight ---" << endl;
    cout << "Enter Flight ID (e.g., 6E2101): ";
    cin >> newFlight.flightID;
    cout << "Enter Source Airport (e.g., DEL): ";
    cin >> newFlight.source;
    cout << "Enter Destination Airport (e.g., BOM): ";
    cin >> newFlight.destination;
    cout << "Enter Departure Time (e.g., 10:30): ";
    cin >> newFlight.departureTime;
    cout << "Enter Total Seats: ";
    cin >> newFlight.totalSeats;
    cout << "Enter Price: ";
    cin >> newFlight.price;

    newFlight.availableSeats = newFlight.totalSeats; // Starts with all seats available

    // DSA CONCEPT: Graph
    // Adds the new flight (edge) to the adjacency list for the source airport (vertex).
    flightGraph[newFlight.source].push_back(newFlight);

    cout << "Flight " << newFlight.flightID << " from " << newFlight.source << " to " << newFlight.destination << " added." << endl;
}

// Removes a flight (edge) from the graph.
void AirlineSystem::removeFlight() {
    string flightID;
    cout << "Enter Flight ID to remove: ";
    cin >> flightID;

    bool found = false;
    // We must iterate through the entire graph (map)
    for (auto& pair : flightGraph) {
        // 'pair.second' is the std::list (Linked List) of flights
        // We iterate through the list to find the flight
        for (auto it = pair.second.begin(); it != pair.second.end(); ++it) {
            if (it->flightID == flightID) {
                // DSA CONCEPT: Linked List
                // erase() is efficient for std::list
                pair.second.erase(it);
                found = true;
                cout << "Flight " << flightID << " removed." << endl;
                return;
            }
        }
    }

    if (!found) {
        cout << "Flight " << flightID << " not found." << endl;
    }
}

// Searches for direct flights (a simple edge lookup).
vector<Flight> AirlineSystem::searchDirectFlights(string src, string dest) {
    vector<Flight> results;

    // DSA CONCEPT: Graph (Adjacency List Lookup)
    // We directly access the list of flights from the source airport.
    // This is O(1) average-case thanks to the hash map.
    if (flightGraph.count(src) == 0) {
        return results; // No flights from this source
    }

    // Now, we just search the linked list for the destination
    for (Flight& f : flightGraph.at(src)) {
        if (f.destination == dest) {
            results.push_back(f);
        }
    }
    return results;
}

// Searches for 1-stop connecting flights (pathfinding).
vector<vector<Flight>> AirlineSystem::searchConnectingFlights(string src, string dest) {
    vector<vector<Flight>> results;

    // DSA CONCEPT: Graph Traversal (BFS-style, depth 2)
    
    // 1. Check if source exists (O(1) average)
    if (flightGraph.count(src) == 0) {
        return results; // No flights from source
    }

    // 2. Get all "Leg 1" flights from the source
    // (Iterate through the first linked list)
    for (Flight& leg1 : flightGraph.at(src)) {
        string stopOver = leg1.destination;
        
        // Don't fly back to the source!
        if (stopOver == src) continue;

        // 3. Check if any flights leave from the "stopOver" airport (O(1) average)
        if (flightGraph.count(stopOver) > 0) {
            
            // 4. Get all "Leg 2" flights from the stop-over
            // (Iterate through the second linked list)
            for (Flight& leg2 : flightGraph.at(stopOver)) {
                
                // 5. If "Leg 2" is our final destination, we found a path!
                if (leg2.destination == dest) {
                    results.push_back({leg1, leg2});
                }
            }
        }
    }
    return results;
}

// Helper function to find a flight by ID and return a POINTER.
Flight* AirlineSystem::findFlight(string flightID) {
    // Iterate through the whole graph
    for (auto& pair : flightGraph) {
        // Iterate through the list at that airport
        for (Flight& f : pair.second) {
            if (f.flightID == flightID) {
                return &f; // Return the memory address of this flight object
            }
        }
    }
    return nullptr; // Not found
}

// File I/O Methods

void AirlineSystem::loadFlights() {
    ifstream file("flights.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string part;
        Flight f;

        getline(ss, f.flightID, ',');
        getline(ss, f.source, ',');
        getline(ss, f.destination, ',');
        getline(ss, f.departureTime, ',');
        getline(ss, part, ',');
        f.totalSeats = stoi(part);
        getline(ss, part, ',');
        f.price = stof(part);

        f.availableSeats = f.totalSeats; // Default, will be fixed by reconcileData

        flightGraph[f.source].push_back(f);
    }
    file.close();
}

void AirlineSystem::saveFlights() {
    ofstream file("flights.txt");
    for (auto& pair : flightGraph) {
        for (Flight& f : pair.second) {
            file << f.flightID << ","
                 << f.source << ","
                 << f.destination << ","
                 << f.departureTime << ","
                 << f.totalSeats << ","
                 << f.price << endl;
        }
    }
    file.close();
}
