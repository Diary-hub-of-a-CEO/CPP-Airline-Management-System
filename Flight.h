#ifndef FLIGHT_H // If FLIGHT_H is not defined, include the contents below
#define FLIGHT_H  // Define FLIGHT_H to prevent multiple inclusions

#include <string>
#include <map>    // For the passenger tree
#include <queue>  // For the waiting list
#include "Passenger.h"

// This is the main shared data class.
class Flight {
public:
    // Network & Search Data
    std::string flightID;
    std::string source;
    std::string destination;
    std::string departureTime;
    int totalSeats;
    int availableSeats;
    float price;

    // Booking & Passenger Data

    // DSA CONCEPT: Tree (Self-Balancing BST)
    // We use std::map (a Red-Black Tree) to store confirmed passengers.
    // Key: passportID, Value: Passenger object
    // This gives O(log n) search, insertion, and deletion of passengers.
    std::map<std::string, Passenger> confirmedPassengers;

    // DSA CONCEPT: Queue (FIFO)
    // We use std::queue for the waiting list.
    // This ensures passengers are processed in a First-In, First-Out order.
    std::queue<Passenger> waitingList;

    // Constructor to initialize
    Flight() : totalSeats(0), availableSeats(0), price(0.0) {}
};

#endif // FLIGHT_H
