# Airline Reservation System

A comprehensive flight booking and management system implemented in C++ demonstrating various Data Structures and Algorithms concepts.

## 📋 Overview

This airline reservation system manages flight networks, passenger bookings, and waiting lists for domestic Indian flights. The system uses multiple data structures including graphs, trees, queues, and hash maps to efficiently handle flight searches, bookings, and passenger management.

## 🎯 Key Features

### Network Management
- Add and remove flights
- Search for direct flights between airports
- Find 1-stop connecting flights
- Graph-based flight network representation

### Booking System
- Book tickets with automatic seat allocation
- Cancel bookings with automatic waiting list promotion
- View booking details
- Manage passenger lists (confirmed and waiting)

### Data Persistence
- Automatic loading of flights and bookings on startup
- Automatic saving of all data on exit
- File-based storage for flights and bookings

## 🗂️ Project Structure

```
📦 Airline System
├── main.cpp              # Main program with menu interface
├── network.cpp           # Flight network and search algorithms
├── booking.cpp           # Booking and passenger management
├── AirlineSystem.h       # Main class declarations
├── Flight.h              # Flight data structure
├── Booking.h             # Booking data structure
├── Passenger.h           # Passenger data structure
├── flights.txt           # Flight data storage
├── bookings.txt          # Booking data storage
└── README.md             # This file
```

## 🚀 Compilation & Execution

### Compile the System

```bash
g++ main.cpp network.cpp booking.cpp -o airline_system
```

### Run the Program

```bash
.\airline_system
```

### Optional: Compile with Warnings

```bash
g++ -Wall -std=c++11 main.cpp network.cpp booking.cpp -o airline_system
```

## 🏢 Supported Airports

The system includes flights between major Indian airports:

| Code | Airport | City |
|------|---------|------|
| **DEL** | Indira Gandhi International | New Delhi |
| **BOM** | Chhatrapati Shivaji Maharaj International | Mumbai |
| **BLR** | Kempegowda International | Bangalore |
| **MAA** | Chennai International | Chennai |
| **CCU** | Netaji Subhas Chandra Bose International | Kolkata |
| **HYD** | Rajiv Gandhi International | Hyderabad |
| **AMD** | Sardar Vallabhbhai Patel International | Ahmedabad |

## 💡 Data Structures & Algorithms

### 1. **Graph (Adjacency List)**
- **Implementation**: `unordered_map<string, list<Flight>>`
- **Purpose**: Flight network representation
- **Operations**: 
  - Add/remove flights: O(1) average
  - Search direct flights: O(1) lookup + O(k) list traversal
  - Find connecting flights: BFS-style traversal

### 2. **Tree (Red-Black Tree)**
- **Implementation**: `std::map<string, Passenger>`
- **Purpose**: Confirmed passenger list for each flight
- **Operations**: 
  - Add passenger: O(log n)
  - Remove passenger: O(log n)
  - Search passenger: O(log n)

### 3. **Queue (FIFO)**
- **Implementation**: `std::queue<Passenger>`
- **Purpose**: Waiting list for fully booked flights
- **Operations**: 
  - Add to waiting list: O(1)
  - Promote from waiting list: O(1)

### 4. **Hash Table**
- **Implementation**: `unordered_map<string, Booking>`
- **Purpose**: Fast booking lookup by booking ID
- **Operations**: 
  - Search booking: O(1) average
  - Add/remove booking: O(1) average

## 🌎 Real-World Application & Problem Solving

This project is a model of a real-world reservation system and demonstrates how specific data structures are chosen to solve critical business problems:

1.  **The High-Speed Search Problem:**
    * **Problem:** Users demand *instant* search results for flights. A slow system loses customers. Searching a simple list of flights would be too slow.
    * **Solution:** The **Graph** data structure (implemented as an `unordered_map` of `lists`) is the core. It allows the system to find all flights from a source airport in `O(1)` average time, making direct and connecting flight searches incredibly fast.

2.  **The Passenger Management Problem:**
    * **Problem:** A flight with 300+ passengers needs to be managed. Using a simple array or list to find or cancel one passenger would be an `O(n)` operation (slow).
    * **Solution:** The **Red-Black Tree** (`std::map`) stores confirmed passengers. It provides `O(log n)` efficiency for searching, adding, and removing passengers. This is *dramatically* faster and more scalable than a simple list.

3.  **The "Last Seat" & Fairness Problem:**
    * **Problem:** Flights overbook. How do you manage a waiting list *fairly* when a seat becomes available?
    * **Solution:** The **Queue** provides a guaranteed First-In, First-Out (FIFO) mechanism. This isn't just a technical choice; it's a business rule for fairness, and the `std::queue` implements it perfectly.

4.  **The "Find My Booking" Problem:**
    * **Problem:** In a system with millions of bookings, how can a user find their single booking (`6E2101-P001234`) instantly?
    * **Solution:** The master **Hash Table** (`unordered_map`) stores all bookings. It provides `O(1)` average-case lookup. This is the *fastest possible way* to retrieve a record and is the core principle that allows massive-scale systems to feel instantaneous.  

## 📖 Menu Options

### Main Menu
1. **Add Flight** - Add a new flight to the network
2. **Remove Flight** - Remove an existing flight
3. **View Passenger List** - Display confirmed and waiting passengers for a flight
4. **Search Direct Flights** - Find all direct flights between two airports
5. **Search Connecting Flights** - Find 1-stop flights between two airports
6. **Book Ticket** - Book a ticket for a passenger
7. **Cancel Ticket** - Cancel an existing booking
8. **View Booking** - View details of a specific booking
9. **Exit** - Save data and exit the system

## 📝 File Formats

### flights.txt
```csv
FlightID,Source,Destination,DepartureTime,TotalSeats,Price
6E2101,DEL,BOM,06:00,180,5500
```

### bookings.txt
```csv
BookingID,FlightID,PassengerName,PassportID,Status
6E2101-P001234,6E2101,Rajesh Kumar,P001234,Confirmed
```

## 🔄 System Workflow

1. **Startup**: System loads flights and bookings from text files
2. **Reconciliation**: Rebuilds in-memory data structures (trees, queues)
3. **User Interaction**: Menu-driven interface for all operations
4. **Shutdown**: Automatically saves all changes back to files

## 🧪 Sample Usage

### Searching for Flights
```
Enter source airport: DEL
Enter destination airport: BOM

--- Direct Flights ---
  > Flight: 6E2101 (DEL -> BOM), Time: 06:00, Price: ₹5500, Seats Left: 178
```

### Booking a Ticket
```
Enter Flight ID: 6E2101
Enter Passenger Name: Rajesh Kumar
Enter Passport ID: P001234

Booking Confirmed. Your Booking ID is: 6E2101-P001234
```

### Cancellation with Waiting List Promotion
When a confirmed booking is cancelled, the system automatically:
1. Removes the passenger from the confirmed list
2. Checks the waiting list queue
3. Promotes the next waiting passenger to confirmed status
4. Updates their booking status automatically

## 👥 Team Structure

This project demonstrates a multi-file C++ architecture with clear separation of concerns:

- **Sahil Makhijani (24/SE/150) (Network Specialist)**: Implemented graph operations, flight search algorithms, and network management
- **Prayag Dhamija (24/SE/131) (Booking Specialist)**: Implemented booking system, passenger management, and waiting list logic

Both modules share the `Flight` data structure and integrate seamlessly through the `AirlineSystem` class.

## 🛠️ Requirements

- **Compiler**: g++ (MinGW for Windows)
- **C++ Standard**: C++11 or higher
- **Dependencies**: Standard C++ Library only (no external libraries)

## 📚 Learning Outcomes

This project demonstrates:
- Multi-file C++ project organization
- Object-oriented design principles
- Practical application of DSA concepts
- File I/O operations
- Memory management (pointers and references)
- STL container usage
- Graph traversal algorithms
- Real-world system design

## 📄 License

This is an academic project created for Data Structures Lab (3rd Semester).

---

**Developed as part of SE 3rd Semester DS Lab Project**
