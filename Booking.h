#ifndef BOOKING_H
#define BOOKING_H

#include <string>

// A simple class to hold booking data.
// This is what will be stored in the main booking hash table.
class Booking {
public:
    std::string bookingID;
    std::string flightID;
    std::string passengerName;
    std::string passportID; // Used to link to the passenger in the flight's tree
    std::string status;     // "Confirmed" or "Waiting"
};

#endif // BOOKING_H
