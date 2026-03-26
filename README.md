# Vehicle Parking Management System 🅿️

I built this project to practice OOP concepts in C++. It simulates a real parking lot — you can park bikes, cars and trucks, and the system automatically assigns slots and calculates fees based on how long the vehicle stayed.

---

## Features

- Park vehicles with automatic slot allocation
- Remove vehicles with real-time fee calculation based on actual duration
- Supports three vehicle types — Bike, Car, Truck — each with different hourly rates
- Search any vehicle instantly by license plate
- View all slot statuses (occupied / available) at a glance
- Parking history log with total revenue tracking
- Statistics dashboard showing occupancy rate and revenue
- Input validation — handles duplicate plates, full parking, and invalid inputs

---

## Fee Structure

| Vehicle Type | Rate |
|---|---|
| Bike | ₹5 / hour |
| Car | ₹10 / hour |
| Truck | ₹20 / hour |

Minimum charge is 1 hour. Additional time is calculated proportionally using the system clock.

---

## Tech Stack

- **Language:** C++ (C++11)
- **OOP Concepts:** Inheritance · Polymorphism · Encapsulation · Abstraction
- **STL:** `vector` · `map` · `shared_ptr`
- **Time tracking:** `<chrono>` library for real-time duration
- **Tools:** VS Code · g++ · Git

---

## Class Structure

```
Vehicle (Base Class)
├── Bike     → ₹5/hour
├── Car      → ₹10/hour
└── Truck    → ₹20/hour

ParkingSlot    → manages individual slot state
ParkingRecord  → stores history for each completed session
ParkingSystem  → core logic: allocate, deallocate, search, stats
```

---

## How to Run

### Run online — no setup needed
1. Go to [onlinegdb.com](https://onlinegdb.com/DScOR_A0K)
2. Set language to **C++14**
3. Paste the contents of `parking_system.cpp`
4. Click **Run**

### Run locally

**Requirements:** g++ compiler, Git

```bash
# Clone the repo
git clone https://github.com/YOUR_USERNAME/vehicle-parking-system.git
cd vehicle-parking-system

# Compile
g++ -std=c++11 -o parking_system parking_system.cpp

# Run
./parking_system        # Linux / Mac
parking_system.exe      # Windows
```

**Windows note:** If you see garbled characters, run `chcp 65001` in your terminal before running the program. This sets the terminal to UTF-8 encoding.

---

## Sample Output

```
✅ SUCCESS! Vehicle parked successfully!
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
📍 Slot Number: 1
🚗 Vehicle Type: Car
🔖 License Plate: DL01AB1234
⏰ Entry Time: Thu Mar 26 10:30:00 2026
💰 Fee Rate: ₹10/hour

✅ VEHICLE EXIT DETAILS
⏰ Exit Time: Thu Mar 26 12:45:00 2026
⏱️  Duration: 2.25 hours
💵 TOTAL FEE: ₹22.50
```
![Terminal Screenshot](Screenshot.png)
---

## OOP Concepts Used

| Concept | Where |
|---|---|
| Inheritance | `Bike`, `Car`, `Truck` extend the `Vehicle` base class |
| Polymorphism | `displayInfo()` overridden in each derived class |
| Encapsulation | Private members with public getters/setters |
| Abstraction | `ParkingSystem` hides internal slot logic from the user |
| Smart Pointers | `shared_ptr<Vehicle>` for safe memory management |

---

## How to Change Settings

**Parking capacity** — edit line in `main()`:
```cpp
const int TOTAL_SLOTS = 20; // change this number
```

**Fee rates** — edit each vehicle class constructor:
```cpp
Bike(string plate)  : Vehicle(plate, "Bike", 5.0)  {}  // change 5.0
Car(string plate)   : Vehicle(plate, "Car", 10.0)  {}  // change 10.0
Truck(string plate) : Vehicle(plate, "Truck", 20.0){} // change 20.0
```

---

## What I Learned

Working on this project helped me understand the actual implementation of OOP concepts — I knew inheritance and classes in theory from college, but writing the `Bike`, `Car`, and `Truck` classes that inherit from `Vehicle` made it click for the first time in a practical way.

The part that took me the longest to understand was `shared_ptr` — I had never used smart pointers before and had to look it up while going through the code. Understanding why it is safer than a raw pointer for managing the parked vehicle's memory was a new concept for me.

Compiling the project did not go smoothly at first — I ran into 2-3 errors related to function definitions before it finally ran correctly. Debugging those errors taught me more about how C++ handles declarations and definitions across a large file than any lecture did.

If I think about this as a real parking lot, I feel the most useful feature for the owner would be the Statistics and Revenue dashboard — knowing at a glance how many slots are occupied, what the occupancy rate is, and how much revenue has been collected that day is something any parking lot owner would actually need to manage their business.

---

## Project Structure

```
vehicle-parking-system/
├── parking_system.cpp   ← full source code
├── Makefile             ← build automation
└── README.md            ← this file
```

---

## Author

**Astha Yadav**
B.Tech CSE — Galgotias University (2022–2026) · CGPA: 8.99

[LinkedIn](https://www.linkedin.com/in/astha-yadav-69646b31b?) · [GitHub](https://github.com/yadavastha) · [LeetCode](https://leetcode.com/u/asthayadav1505/)