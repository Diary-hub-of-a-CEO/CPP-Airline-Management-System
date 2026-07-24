#ifndef AIRLINE_SYSTEM_H
#define AIRLINE_SYSTEM_H

#include <string>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include "Flight.h"
#include "Booking.h"

// This is the main class that manages the entire system.
// It contains the data structures and methods from both blueprints.
class AirlineSystem {
private:
    // Core Data Structure

    // DSA CONCEPT: Graph (Adjacency List)
    // We use a hash map (unordered_map) where the key is the source airport.
    // The value is a std::list (Linked List) of all flights from that airport.
    std::unordered_map<std::string, std::list<Flight>> flightGraph;

    // Core Data Structure

    // DSA CONCEPT: Hash Table
    // We use a hash map (unordered_map) to store ALL bookings.
    // Key: bookingID, Value: Booking object
    // This gives O(1) average-case lookup for any booking in the system.
    std::unordered_map<std::string, Booking> allBookings;

    // File I/O Methods (Private)
    void loadFlights();
    void saveFlights();
    void loadBookings();
    void saveBookings();
    void reconcileData(); // Re-populates trees/queues after loading

public:
    // Constructor & Destructor for automatic data loading/saving
    AirlineSystem();
    ~AirlineSystem();

    // Helper function (used by both)
    // Finds a flight by ID and returns a pointer to it.
    Flight* findFlight(std::string flightID);

    // Network & Search Methods
    void addFlight();
    void removeFlight();
    std::vector<Flight> searchDirectFlights(std::string src, std::string dest);
    std::vector<std::vector<Flight>> searchConnectingFlights(std::string src, std::string dest);
    void viewFlightNetwork(); // Helper to see the graph

    // Booking & Passenger Methods
    void bookTicket();
    void cancelTicket();
    void viewBooking();
    void viewPassengersOnFlight();
};

#endif // AIRLINE_SYSTEM_H
