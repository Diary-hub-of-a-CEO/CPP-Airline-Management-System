#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
#include "AirlineSystem.h"

using namespace std;

// Menu Helper Functions
void adminMenu(AirlineSystem& airline);
void userMenu(AirlineSystem& airline);

// Display Helper Functions
void displayFlights(const vector<Flight>& flights);
void displayConnectingFlights(const vector<vector<Flight>>& flights);

int main() {
    // This one line creates the system and loads all data
    AirlineSystem airline; 

    int choice;
    while (true) {
        cout << "\n===== Airline Reservation System =====" << endl;
        cout << "1. Admin Menu" << endl;
        cout << "2. User Menu" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                adminMenu(airline);
                break;
            case 2:
                userMenu(airline);
                break;
            case 0:
                return 0; // Destructor will be called, saving data
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
}

void adminMenu(AirlineSystem& airline) {
    int choice;
    while (true) {
        cout << "\n--- Admin Menu ---" << endl;
        cout << "1. Add Flight" << endl;
        cout << "2. Remove Flight" << endl;
        cout << "3. View Passenger List for Flight" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "Enter your choice: ";

        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                airline.addFlight();
                break;
            case 2:
                airline.removeFlight();
                break;
            case 3:
                airline.viewPassengersOnFlight();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice." << endl;
        }
    }
}

void userMenu(AirlineSystem& airline) {
    int choice;
    while (true) {
        cout << "\n--- User Menu ---" << endl;
        cout << "1. Search Flights" << endl;
        cout << "2. Book Ticket" << endl;
        cout << "3. Cancel Ticket" << endl;
        cout << "4. View My Booking" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "Enter your choice: ";

        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                string src, dest;
                cout << "Enter Source Airport: ";
                cin >> src;
                cout << "Enter Destination Airport: ";
                cin >> dest;

                cout << "\n--- Direct Flights ---" << endl;
                vector<Flight> direct = airline.searchDirectFlights(src, dest);
                displayFlights(direct);

                cout << "\n--- 1-Stop Connecting Flights ---" << endl;
                vector<vector<Flight>> connecting = airline.searchConnectingFlights(src, dest);
                displayConnectingFlights(connecting);
                break;
            }
            case 2:
                airline.bookTicket();
                break;
            case 3:
                airline.cancelTicket();
                break;
            case 4:
                airline.viewBooking();
                break;
            case 0:
                return;
            default:
                cout << "Invalid choice." << endl;
        }
    }
}

void displayFlights(const vector<Flight>& flights) {
    if (flights.empty()) {
        cout << "(No direct flights found)" << endl;
        return;
    }
    for (const auto& f : flights) {
       cout << "  > Flight: " << f.flightID 
           << " (" << f.source << " -> " << f.destination << ")"
           << ", Time: " << f.departureTime
           << ", Price: Rs." << f.price
           << ", Seats Left: " << f.availableSeats << endl;
    }
}

void displayConnectingFlights(const vector<vector<Flight>>& flights) {
    if (flights.empty()) {
        cout << "(No 1-stop flights found)" << endl;
        return;
    }
    for (const auto& pair : flights) {
        const Flight& leg1 = pair[0];
        const Flight& leg2 = pair[1];
        float totalPrice = leg1.price + leg2.price;

        cout << "  > Connection: " << leg1.source << " -> " << leg1.destination << " -> " << leg2.destination << endl;
        cout << "    Leg 1: " << leg1.flightID << " (" << leg1.departureTime << ") - Rs." << leg1.price << endl;
        cout << "    Leg 2: " << leg2.flightID << " (" << leg2.departureTime << ") - Rs." << leg2.price << endl;
        cout << "    Total Price: Rs." << totalPrice 
             << ", Seats Left: " << min(leg1.availableSeats, leg2.availableSeats) << endl;
    }
}
