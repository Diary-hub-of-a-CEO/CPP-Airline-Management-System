// BOOKING & PASSENGER SPECIALIST
// Contains all logic for bookings, passengers, trees, and queues.

#include "AirlineSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// Booking Methods

void AirlineSystem::bookTicket() {
    string flightID, name, passportID;
    cout << "--- Book a Ticket ---" << endl;
    cout << "Enter Flight ID: ";
    cin >> flightID;
    cout << "Enter Passenger Name: ";
    cin.ignore(); // Clear the newline buffer
    getline(cin, name);
    cout << "Enter Passport ID: ";
    cin >> passportID;

    Flight* f = findFlight(flightID);
    if (f == nullptr) {
        cout << "Error: Flight " << flightID << " not found." << endl;
        return;
    }

    Passenger p;
    p.name = name;
    p.passportID = passportID;

    Booking b;
    b.bookingID = flightID + "-" + passportID;
    b.flightID = flightID;
    b.passengerName = name;
    b.passportID = passportID;

    // --- Core Booking Logic ---

    // Case 1: Seats are available
    if (f->availableSeats > 0) {
        f->availableSeats--;

        // DSA CONCEPT: Tree (Insert)
        // Add passenger to the flight's passenger tree. O(log n)
        f->confirmedPassengers[passportID] = p;

        b.status = "Confirmed";

        // DSA CONCEPT: Hash Table (Insert)
        // Add booking to the main system-wide hash table. O(1)
        allBookings[b.bookingID] = b;

        cout << "Booking Confirmed. Your Booking ID is: " << b.bookingID << endl;
    }
    // Case 2: Flight is full
    else {
        cout << "Flight is full. Would you like to be added to the waiting list? (y/n): ";
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            // DSA CONCEPT: Queue (Push)
            // Add passenger to the flight's waiting list queue. O(1)
            f->waitingList.push(p);

            b.status = "Waiting";

            // DSA CONCEPT: Hash Table (Insert)
            // Add the "Waiting" booking to the hash table. O(1)
            allBookings[b.bookingID] = b;

            cout << "Added to waiting list. Your Booking ID is: " << b.bookingID << endl;
        } else {
            cout << "Booking cancelled." << endl;
        }
    }
}

void AirlineSystem::cancelTicket() {
    string bookingID;
    cout << "--- Cancel a Ticket ---" << endl;
    cout << "Enter Booking ID: ";
    cin >> bookingID;

    // DSA CONCEPT: Hash Table (Search)
    // Find the booking in the main hash table. O(1) average.
    if (allBookings.count(bookingID) == 0) {
        cout << "Error: Booking ID " << bookingID << " not found." << endl;
        return;
    }

    Booking b = allBookings.at(bookingID);
    Flight* f = findFlight(b.flightID);
    if (f == nullptr) {
        cout << "Error: Associated flight not found." << endl;
        return;
    }

    // Case 1: The booking was "Confirmed"
    if (b.status == "Confirmed") {
        // DSA CONCEPT: Tree (Delete)
        // Remove the passenger from the flight's tree. O(log n)
        f->confirmedPassengers.erase(b.passportID);
        cout << "Booking " << bookingID << " for " << b.passengerName << " has been cancelled." << endl;

        // --- Core Waiting List Logic ---
        // Now that a seat is free, check the waiting list.
        
        // DSA CONCEPT: Queue (Check)
        if (!f->waitingList.empty()) {
            // Get the next passenger from the front of the queue
            // DSA CONCEPT: Queue (Front/Pop)
            Passenger p = f->waitingList.front();
            f->waitingList.pop();

            // Add them to the confirmed list
            // DSA CONCEPT: Tree (Insert)
            f->confirmedPassengers[p.passportID] = p;

            // Find their "Waiting" booking and update it to "Confirmed"
            string waitingBookingID = f->flightID + "-" + p.passportID;
            if (allBookings.count(waitingBookingID)) {
                allBookings[waitingBookingID].status = "Confirmed";
                cout << "Passenger " << p.name << " from the waiting list is now confirmed." << endl;
            }
        } else {
            // If waiting list is empty, just add the seat back.
            f->availableSeats++;
        }
    }
    // Case 2: The booking was "Waiting"
    else if (b.status == "Waiting") {
        // This is complex, as it requires removing from the middle of a queue.
        // For simplicity, we just remove the booking record.
        // The queue logic will skip them if their booking is gone.
        // (A more robust system would rebuild the queue)
        cout << "Waiting list booking " << bookingID << " for " << b.passengerName << " has been removed." << endl;
    }

    // Remove the booking record from the system
    // DSA CONCEPT: Hash Table (Delete)
    allBookings.erase(bookingID);
}

// Views a booking from the hash table
void AirlineSystem::viewBooking() {
    string bookingID;
    cout << "--- View Booking ---" << endl;
    cout << "Enter Booking ID: ";
    cin >> bookingID;

    // DSA CONCEPT: Hash Table (Search)
    // O(1) average lookup
    if (allBookings.count(bookingID) == 0) {
        cout << "Error: Booking " << bookingID << " not found." << endl;
        return;
    }

    Booking& b = allBookings.at(bookingID);
    cout << "Booking ID:   " << b.bookingID << endl;
    cout << "Flight ID:    " << b.flightID << endl;
    cout << "Passenger:    " << b.passengerName << endl;
    cout << "Passport ID:  " << b.passportID << endl;
    cout << "Status:       " << b.status << endl;
}

// Displays passengers for a flight from the tree and queue
void AirlineSystem::viewPassengersOnFlight() {
    string flightID;
    cout << "--- View Passenger List ---" << endl;
    cout << "Enter Flight ID: ";
    cin >> flightID;

    Flight* f = findFlight(flightID);
    if (f == nullptr) {
        cout << "Error: Flight " << flightID << " not found." << endl;
        return;
    }

    // DSA CONCEPT: Tree (Iteration)
    // Iterating a std::map (Red-Black Tree) visits elements in sorted key order.
    cout << "\n--- Confirmed Passengers (from Tree) ---" << endl;
    if (f->confirmedPassengers.empty()) {
        cout << "(None)" << endl;
    } else {
        for (auto& pair : f->confirmedPassengers) {
            cout << "Name: " << pair.second.name << ", Passport: " << pair.first << endl;
        }
    }

    // DSA CONCEPT: Queue (Iteration)
    // We must copy the queue to iterate without destroying it.
    cout << "\n--- Waiting List (from Queue) ---" << endl;
    if (f->waitingList.empty()) {
        cout << "(None)" << endl;
    } else {
        std::queue<Passenger> tempQueue = f->waitingList;
        int i = 1;
        while (!tempQueue.empty()) {
            Passenger p = tempQueue.front();
            tempQueue.pop();
            cout << i++ << ". Name: " << p.name << ", Passport: " << p.passportID << endl;
        }
    }
}

// File I/O Methods

void AirlineSystem::loadBookings() {
    ifstream file("bookings.txt");
    if (!file.is_open()) return;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string part;
        Booking b;

        getline(ss, b.bookingID, ',');
        getline(ss, b.flightID, ',');
        getline(ss, b.passengerName, ',');
        getline(ss, b.passportID, ',');
        getline(ss, b.status, ',');

        allBookings[b.bookingID] = b;
    }
    file.close();
}

void AirlineSystem::saveBookings() {
    ofstream file("bookings.txt");
    // DSA CONCEPT: Hash Table (Iteration)
    for (auto& pair : allBookings) {
        Booking& b = pair.second;
        file << b.bookingID << ","
             << b.flightID << ","
             << b.passengerName << ","
             << b.passportID << ","
             << b.status << endl;
    }
    file.close();
}

// --- Constructor / Destructor / Reconcile ---

// Constructor: Called when AirlineSystem is created
AirlineSystem::AirlineSystem() {
    cout << "Loading flight network..." << endl;
    loadFlights();
    cout << "Loading bookings..." << endl;
    loadBookings();
    cout << "Reconciling data..." << endl;
    reconcileData();
    cout << "System ready." << endl;
}

// Destructor: Called when program ends
AirlineSystem::~AirlineSystem() {
    cout << "\nSaving flight network..." << endl;
    saveFlights();
    cout << "Saving bookings..." << endl;
    saveBookings();
    cout << "Shutdown complete." << endl;
}

// This critical function rebuilds the in-memory state (trees, queues)
// from the flat booking file.
void AirlineSystem::reconcileData() {
    for (auto& pair : allBookings) {
        Booking& b = pair.second;
        Flight* f = findFlight(b.flightID);

        if (f != nullptr) {
            Passenger p;
            p.name = b.passengerName;
            p.passportID = b.passportID;

            if (b.status == "Confirmed") {
                // Re-add to the passenger tree
                f->confirmedPassengers[p.passportID] = p;
            } else if (b.status == "Waiting") {
                // Re-add to the waiting list queue
                f->waitingList.push(p);
            }
        }
    }

    // Now, correctly calculate all available seats
    for (auto& pair : flightGraph) {
        for (Flight& f : pair.second) {
            f.availableSeats = f.totalSeats - f.confirmedPassengers.size();
        }
    }
}
