# 🅿️ Vehicle Parking Management System

## 📋 Overview

I built this project to practice OOP concepts in C++. It simulates a real parking lot — you can park bikes, cars and trucks, and the system automatically assigns slots and calculates fees based on how long the vehicle stayed..

---

## ✨ Features

### Core Functionality
- ✅ **Automatic Slot Allocation** - Finds and assigns the first available parking slot
- ✅ **Multiple Vehicle Types** - Supports Bikes, Cars, and Trucks with different rates
- ✅ **Real-time Fee Calculation** - Calculates parking fees based on actual duration
- ✅ **Entry/Exit Tracking** - Records precise timestamps for all transactions
- ✅ **Search Functionality** - Quick vehicle lookup by license plate
- ✅ **Parking History** - Complete log of all completed parking sessions
- ✅ **Statistics Dashboard** - Real-time occupancy and revenue reports
- ✅ **Menu-Driven Interface** - User-friendly console navigation

### Technical Highlights
- 🎯 **OOP Design** - Implements inheritance, encapsulation, and polymorphism
- ⏰ **Accurate Time Tracking** - Uses C++ `<chrono>` library for precise duration calculation
- 🛡️ **Input Validation** - Prevents duplicate entries and invalid operations
- 💾 **Smart Pointers** - Memory-safe implementation using `shared_ptr`
- 📊 **STL Containers** - Efficient data management with vectors and maps

---

## 💰 Fee Structure

| Vehicle Type | Rate per Hour | Emoji |
|--------------|---------------|-------|
| **Bike**     | ₹5/hour       | 🏍️    |
| **Car**      | ₹10/hour      | 🚗    |
| **Truck**    | ₹20/hour      | 🚚    |

**Note:** Minimum charge is for 1 hour. Fractional hours are calculated proportionally.

---

## 🏗️ System Architecture

### Class Hierarchy

```
Vehicle (Base Class)
├── Bike (Derived)
├── Car (Derived)
└── Truck (Derived)

ParkingSlot (Manages individual slots)
ParkingSystem (Main controller)
ParkingRecord (History tracking)
```

### Key Classes

#### 1. **Vehicle** (Abstract Base Class)
- Properties: license plate, vehicle type, entry time, fee per hour
- Methods: `displayInfo()`, `calculateFee()`, `calculateParkingDuration()`

#### 2. **Bike, Car, Truck** (Derived Classes)
- Inherit from Vehicle
- Override `displayInfo()` with custom formatting
- Each has a specific fee rate

#### 3. **ParkingSlot**
- Manages individual parking slot state
- Methods: `allocate()`, `deallocate()`, `displaySlotInfo()`

#### 4. **ParkingSystem**
- Central management system
- Handles all operations: park, remove, search, statistics
- Maintains parking history and current state

#### 5. **ParkingRecord**
- Stores completed parking session data
- Used for history and revenue tracking

---

## 🚀 Installation & Compilation

### Prerequisites
- **g++** compiler (GCC 4.8.1 or higher)
- C++11 standard support
- Linux, macOS, or Windows (with MinGW)

### Compilation Instructions

#### Using Makefile (Recommended)
```bash
# Compile the program
make

# Compile and run immediately
make run

# Clean build files
make clean

# Rebuild from scratch
make rebuild

# Show help
make help
```

#### Manual Compilation with g++
```bash
# Basic compilation
g++ -std=c++11 -o parking_system parking_system.cpp

# With optimizations and warnings
g++ -std=c++11 -Wall -Wextra -O2 -o parking_system parking_system.cpp

# Run the program
./parking_system
```

### Platform-Specific Notes

#### Linux/macOS
```bash
g++ -std=c++11 -o parking_system parking_system.cpp
./parking_system
```

#### Windows (MinGW)
```bash
g++ -std=c++11 -o parking_system.exe parking_system.cpp
parking_system.exe
```

---

## 📖 Usage Guide

### Starting the System
```bash
./parking_system
```

### Main Menu Options

```
╔═══════════════════════════════════════════════════════╗
║                    MAIN MENU                          ║
╠═══════════════════════════════════════════════════════╣
║  1. 🚗 Park a Vehicle                                 ║
║  2. 🚀 Remove Vehicle & Calculate Fee                 ║
║  3. 📊 Display All Parking Slots                      ║
║  4. 🔍 Search Vehicle by License Plate                ║
║  5. 📈 View Parking Statistics                        ║
║  6. 📜 View Parking History                           ║
║  7. 💰 Display Fee Rates                              ║
║  8. 🚪 Exit System                                    ║
╚═══════════════════════════════════════════════════════╝
```

### Example Workflow

#### 1. Park a Vehicle
```
Enter your choice: 1
Enter License Plate Number: DL01AB1234

Select Vehicle Type:
1. Bike (₹5/hour)
2. Car (₹10/hour)
3. Truck (₹20/hour)
Enter choice: 2

✅ SUCCESS! Vehicle parked successfully!
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
📍 Slot Number: 1
🚗 Vehicle Type: Car
🔖 License Plate: DL01AB1234
⏰ Entry Time: Mon Jan 15 10:30:45 2024
💰 Fee Rate: ₹10/hour
```

#### 2. Remove Vehicle
```
Enter your choice: 2
Enter License Plate Number: DL01AB1234

✅ VEHICLE EXIT DETAILS
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
License Plate: DL01AB1234
Vehicle Type: Car
Entry Time: Mon Jan 15 10:30:45 2024
⏰ Exit Time: Mon Jan 15 12:45:30 2024
⏱️  Parking Duration: 2.25 hours
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
💵 TOTAL FEE: ₹22.50
```

#### 3. View Statistics
```
📊 CURRENT STATUS:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
   Total Slots: 20
   Occupied Slots: 8
   Available Slots: 12
   Occupancy Rate: 40.0%

🚗 VEHICLE BREAKDOWN:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
   Bikes: 3
   Cars: 4
   Trucks: 1

💰 REVENUE:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
   Current Parked (Potential): ₹125.50
   Total Collected (History): ₹540.00
   Grand Total: ₹665.50
```

---

## 🔧 Configuration

### Changing Parking Capacity
Edit line 632 in `parking_system.cpp`:
```cpp
const int TOTAL_SLOTS = 20;  // Change this value
```

### Modifying Fee Rates
Edit the constructor initialization in each vehicle class:
```cpp
// In parking_system.cpp
Bike(string plate) : Vehicle(plate, "Bike", 5.0) {}   // Change 5.0
Car(string plate) : Vehicle(plate, "Car", 10.0) {}    // Change 10.0
Truck(string plate) : Vehicle(plate, "Truck", 20.0) {} // Change 20.0
```

### Adding New Vehicle Types
1. Create a new class derived from `Vehicle`
2. Set appropriate fee in constructor
3. Add option in `parkVehicle()` switch statement

---

## 🧪 Testing Scenarios

### Basic Operations Test
```bash
1. Park 5 different vehicles (mix of bikes, cars, trucks)
2. Display all slots to verify allocation
3. Search for a specific vehicle
4. Remove 2 vehicles and verify fee calculation
5. View statistics and history
```

### Edge Cases
```bash
1. Try parking the same vehicle twice (should fail)
2. Try removing a non-existent vehicle (should fail)
3. Fill all 20 slots and try parking (should show "Parking Full")
4. Park and immediately remove (should charge minimum 1 hour)
```

---

## 📊 Sample Output

### Welcome Screen
```
╔═══════════════════════════════════════════════════════╗
║                                                       ║
║      🅿️  VEHICLE PARKING MANAGEMENT SYSTEM 🅿️        ║
║                                                       ║
║            Welcome to Smart Parking!                  ║
║                                                       ║
╚═══════════════════════════════════════════════════════╝
```

### Parking History
```
License Plate   Type      Duration    Fee         
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
DL01AB1234     Car       2.25 hrs    ₹22.50
MH02CD5678     Bike      1.50 hrs    ₹7.50
KA03EF9012     Truck     3.00 hrs    ₹60.00
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
💰 Total Revenue Collected: ₹90.00
📊 Total Vehicles Served: 3
```

---

## 🛠️ Troubleshooting

### Compilation Errors

**Error: 'chrono' is not a member of 'std'**
```bash
# Solution: Ensure C++11 or higher
g++ -std=c++11 -o parking_system parking_system.cpp
```

**Error: 'make_shared' was not declared**
```bash
# Solution: Add -std=c++11 flag
g++ -std=c++11 parking_system.cpp -o parking_system
```

### Runtime Issues

**Issue: Input not working properly**
- Solution: The program uses `cin.ignore()` to handle input buffer. This is normal behavior.

**Issue: Time showing incorrect**
- Solution: Ensure system time is set correctly. The program uses system clock.

---

## 🎓 OOP Concepts Demonstrated

1. **Inheritance** - Vehicle base class with Bike, Car, Truck derived classes
2. **Polymorphism** - Virtual `displayInfo()` method with different implementations
3. **Encapsulation** - Private members with public getters/setters
4. **Abstraction** - Clean interfaces hiding complex implementation
5. **Composition** - ParkingSlot contains Vehicle objects
6. **STL Usage** - Vectors, maps for efficient data structures

---

## 📈 Future Enhancements

Potential features for expansion:
- 🔐 User authentication for operators
- 🎫 Ticket printing functionality
- 💳 Multiple payment modes
- 📧 Email/SMS notifications
- 🗄️ Database integration for persistence
- 🌐 Web-based GUI interface
- 📱 Mobile app integration
- 🎯 Reserved parking for VIPs
- 💸 Discount schemes for long-term parking
- 📊 Advanced analytics and reporting

---

## 👨‍💻 Technical Specifications

- **Language:** C++
- **Standard:** C++11 or higher
- **Compiler:** g++ (GCC 4.8.1+)
- **Dependencies:** Standard Library only
- **Platform:** Cross-platform (Linux, macOS, Windows)
- **Memory Management:** Smart pointers (shared_ptr)
- **Time Library:** std::chrono
- **Containers:** std::vector, std::map

---

## 📖 What I Learned

Working on this project helped me understand the **actual implementation**
of OOP concepts — I knew inheritance and classes in theory from college,
but writing the `Bike`, `Car`, and `Truck` classes that inherit from
`Vehicle` made it click for the first time in a practical way.

The part that took me the longest to understand was `shared_ptr` — I had
never used smart pointers before and had to look it up while going through
the code. Understanding why it is safer than a raw pointer for managing
the parked vehicle's memory was a new concept for me.

Compiling the project did not go smoothly at first — I ran into 2-3 errors
related to function definitions before it finally ran correctly. Debugging
those errors taught me more about how C++ handles declarations and
definitions across a large file than any lecture did.

If I think about this as a real parking lot, I feel the most useful feature
for the owner would be the **Statistics and Revenue dashboard** — knowing
at a glance how many slots are occupied, what the occupancy rate is, and
how much revenue has been collected that day is something any parking
lot owner would actually need to manage their business.

---

## 📝 License

This project is open-source and available for educational purposes.

---

## 🙋‍♂️ Support

For issues, questions, or contributions:
- Review the code comments for implementation details
- Check the troubleshooting section above
- Modify and extend as per your requirements

---

## 🎉 Acknowledgments

Built with modern C++ practices and OOP principles for educational demonstration.

---

**Happy Parking! 🚗🅿️**
