#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <memory>

using namespace std;
using namespace chrono;

// ==================== BASE VEHICLE CLASS ====================
class Vehicle {
protected:
    string licensePlate;
    string vehicleType;
    system_clock::time_point entryTime;
    double feePerHour;

public:
    Vehicle(string plate, string type, double fee) 
        : licensePlate(plate), vehicleType(type), feePerHour(fee) {
        entryTime = system_clock::now();
    }

    virtual ~Vehicle() {}

    string getLicensePlate() const { return licensePlate; }
    string getVehicleType() const { return vehicleType; }
    double getFeePerHour() const { return feePerHour; }
    system_clock::time_point getEntryTime() const { return entryTime; }

    virtual void displayInfo() const {
        time_t entry = system_clock::to_time_t(entryTime);
        cout << "License Plate: " << licensePlate << endl;
        cout << "Vehicle Type: " << vehicleType << endl;
        cout << "Entry Time: " << ctime(&entry);
        cout << "Fee Rate: ₹" << feePerHour << "/hour" << endl;
    }

    double calculateParkingDuration() const {
        auto now = system_clock::now();
        duration<double> elapsed = now - entryTime;
        return elapsed.count() / 3600.0; // Convert seconds to hours
    }

    virtual double calculateFee() const {
        double hours = calculateParkingDuration();
        // Minimum charge for 1 hour
        if (hours < 1.0) hours = 1.0;
        return hours * feePerHour;
    }
};

// ==================== DERIVED VEHICLE CLASSES ====================
class Bike : public Vehicle {
public:
    Bike(string plate) : Vehicle(plate, "Bike", 5.0) {}

    void displayInfo() const override {
        cout << "\n🏍️  BIKE DETAILS" << endl;
        cout << "==================" << endl;
        Vehicle::displayInfo();
    }
};

class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate, "Car", 10.0) {}

    void displayInfo() const override {
        cout << "\n🚗 CAR DETAILS" << endl;
        cout << "==================" << endl;
        Vehicle::displayInfo();
    }
};

class Truck : public Vehicle {
public:
    Truck(string plate) : Vehicle(plate, "Truck", 20.0) {}

    void displayInfo() const override {
        cout << "\n🚚 TRUCK DETAILS" << endl;
        cout << "==================" << endl;
        Vehicle::displayInfo();
    }
};

// ==================== PARKING SLOT CLASS ====================
class ParkingSlot {
private:
    int slotNumber;
    bool isOccupied;
    shared_ptr<Vehicle> parkedVehicle;

public:
    ParkingSlot(int number) : slotNumber(number), isOccupied(false), parkedVehicle(nullptr) {}

    int getSlotNumber() const { return slotNumber; }
    bool getIsOccupied() const { return isOccupied; }
    shared_ptr<Vehicle> getParkedVehicle() const { return parkedVehicle; }

    bool allocate(shared_ptr<Vehicle> vehicle) {
        if (!isOccupied) {
            parkedVehicle = vehicle;
            isOccupied = true;
            return true;
        }
        return false;
    }

    bool deallocate() {
        if (isOccupied) {
            parkedVehicle = nullptr;
            isOccupied = false;
            return true;
        }
        return false;
    }

    void displaySlotInfo() const {
        cout << "Slot " << slotNumber << ": ";
        if (isOccupied && parkedVehicle) {
            cout << "[OCCUPIED] - " << parkedVehicle->getVehicleType() 
                 << " (" << parkedVehicle->getLicensePlate() << ")" << endl;
        } else {
            cout << "[AVAILABLE]" << endl;
        }
    }
};

// ==================== PARKING RECORD CLASS ====================
class ParkingRecord {
public:
    string licensePlate;
    string vehicleType;
    string entryTime;
    string exitTime;
    double duration;
    double fee;

    ParkingRecord(string plate, string type, string entry, string exit, double dur, double f)
        : licensePlate(plate), vehicleType(type), entryTime(entry), 
          exitTime(exit), duration(dur), fee(f) {}

    void display() const {
        cout << left << setw(15) << licensePlate 
             << setw(10) << vehicleType 
             << setw(8) << fixed << setprecision(2) << duration << " hrs"
             << setw(12) << "₹" << fee << endl;
    }
};

// ==================== PARKING SYSTEM CLASS ====================
class ParkingSystem {
private:
    vector<ParkingSlot> slots;
    int totalSlots;
    vector<ParkingRecord> parkingHistory;
    map<string, int> vehicleSlotMap; // Maps license plate to slot number

public:
    ParkingSystem(int capacity) : totalSlots(capacity) {
        for (int i = 1; i <= totalSlots; i++) {
            slots.push_back(ParkingSlot(i));
        }
    }

    void displayWelcomeBanner() const {
        cout << "\n";
        cout << "╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║                                                       ║" << endl;
        cout << "║      🅿️  VEHICLE PARKING MANAGEMENT SYSTEM 🅿️        ║" << endl;
        cout << "║                                                       ║" << endl;
        cout << "║            Welcome to Smart Parking!                  ║" << endl;
        cout << "║                                                       ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\n";
    }

    void displayMenu() const {
        cout << "\n╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║                    MAIN MENU                          ║" << endl;
        cout << "╠═══════════════════════════════════════════════════════╣" << endl;
        cout << "║  1. 🚗 Park a Vehicle                                 ║" << endl;
        cout << "║  2. 🚀 Remove Vehicle & Calculate Fee                 ║" << endl;
        cout << "║  3. 📊 Display All Parking Slots                      ║" << endl;
        cout << "║  4. 🔍 Search Vehicle by License Plate                ║" << endl;
        cout << "║  5. 📈 View Parking Statistics                        ║" << endl;
        cout << "║  6. 📜 View Parking History                           ║" << endl;
        cout << "║  7. 💰 Display Fee Rates                              ║" << endl;
        cout << "║  8. 🚪 Exit System                                    ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\nEnter your choice: ";
    }

    int findAvailableSlot() {
        for (size_t i = 0; i < slots.size(); i++) {
            if (!slots[i].getIsOccupied()) {
                return i;
            }
        }
        return -1; // No available slot
    }

    void parkVehicle() {
        cout << "\n--- PARK A VEHICLE ---" << endl;
        
        int slotIndex = findAvailableSlot();
        if (slotIndex == -1) {
            cout << "\n❌ Sorry! Parking is full. No available slots." << endl;
            return;
        }

        string licensePlate;
        int vehicleType;

        cout << "\nEnter License Plate Number: ";
        cin >> licensePlate;

        // Convert to uppercase for consistency
        transform(licensePlate.begin(), licensePlate.end(), licensePlate.begin(), ::toupper);

        // Check if vehicle already parked
        if (vehicleSlotMap.find(licensePlate) != vehicleSlotMap.end()) {
            cout << "\n❌ Error: Vehicle with license plate " << licensePlate 
                 << " is already parked in slot " << vehicleSlotMap[licensePlate] << "!" << endl;
            return;
        }

        cout << "\nSelect Vehicle Type:" << endl;
        cout << "1. Bike (₹5/hour)" << endl;
        cout << "2. Car (₹10/hour)" << endl;
        cout << "3. Truck (₹20/hour)" << endl;
        cout << "Enter choice: ";
        cin >> vehicleType;

        shared_ptr<Vehicle> vehicle;

        switch (vehicleType) {
            case 1:
                vehicle = make_shared<Bike>(licensePlate);
                break;
            case 2:
                vehicle = make_shared<Car>(licensePlate);
                break;
            case 3:
                vehicle = make_shared<Truck>(licensePlate);
                break;
            default:
                cout << "\n❌ Invalid vehicle type!" << endl;
                return;
        }

        if (slots[slotIndex].allocate(vehicle)) {
            vehicleSlotMap[licensePlate] = slots[slotIndex].getSlotNumber();
            cout << "\n✅ SUCCESS! Vehicle parked successfully!" << endl;
            cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
            cout << "📍 Slot Number: " << slots[slotIndex].getSlotNumber() << endl;
            cout << "🚗 Vehicle Type: " << vehicle->getVehicleType() << endl;
            cout << "🔖 License Plate: " << licensePlate << endl;
            
            time_t entry = system_clock::to_time_t(vehicle->getEntryTime());
            cout << "⏰ Entry Time: " << ctime(&entry);
            cout << "💰 Fee Rate: ₹" << vehicle->getFeePerHour() << "/hour" << endl;
            cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        } else {
            cout << "\n❌ Error: Could not allocate slot!" << endl;
        }
    }

    void removeVehicle() {
        cout << "\n--- REMOVE VEHICLE & CALCULATE FEE ---" << endl;
        
        string licensePlate;
        cout << "\nEnter License Plate Number: ";
        cin >> licensePlate;

        transform(licensePlate.begin(), licensePlate.end(), licensePlate.begin(), ::toupper);

        // Find the vehicle
        auto it = vehicleSlotMap.find(licensePlate);
        if (it == vehicleSlotMap.end()) {
            cout << "\n❌ Error: Vehicle with license plate " << licensePlate << " not found!" << endl;
            return;
        }

        int slotNumber = it->second;
        int slotIndex = slotNumber - 1;

        shared_ptr<Vehicle> vehicle = slots[slotIndex].getParkedVehicle();
        if (!vehicle) {
            cout << "\n❌ Error: Slot data inconsistency!" << endl;
            return;
        }

        // Calculate parking duration and fee
        double duration = vehicle->calculateParkingDuration();
        double fee = vehicle->calculateFee();

        // Get times for record
        time_t entry = system_clock::to_time_t(vehicle->getEntryTime());
        time_t exitTime = system_clock::to_time_t(system_clock::now());
        
        string entryStr = ctime(&entry);
        string exitStr = ctime(&exitTime);
        entryStr.pop_back(); // Remove newline
        exitStr.pop_back();

        // Display exit details
        cout << "\n✅ VEHICLE EXIT DETAILS" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        vehicle->displayInfo();
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "⏰ Exit Time: " << exitStr << endl;
        cout << "⏱️  Parking Duration: " << fixed << setprecision(2) << duration << " hours" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "💵 TOTAL FEE: ₹" << fixed << setprecision(2) << fee << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;

        // Add to parking history
        parkingHistory.push_back(ParkingRecord(
            licensePlate, 
            vehicle->getVehicleType(), 
            entryStr, 
            exitStr, 
            duration, 
            fee
        ));

        // Deallocate slot
        slots[slotIndex].deallocate();
        vehicleSlotMap.erase(licensePlate);

        cout << "\n✅ Vehicle removed successfully! Slot " << slotNumber << " is now available." << endl;
        cout << "💰 Please collect ₹" << fixed << setprecision(2) << fee << " from the customer." << endl;
    }

    void displayAllSlots() const {
        cout << "\n╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║              PARKING SLOTS STATUS                     ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\n";

        int occupiedCount = 0;
        for (const auto& slot : slots) {
            slot.displaySlotInfo();
            if (slot.getIsOccupied()) occupiedCount++;
        }

        cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "📊 Total Slots: " << totalSlots << endl;
        cout << "🚗 Occupied: " << occupiedCount << endl;
        cout << "✅ Available: " << (totalSlots - occupiedCount) << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
    }

    void searchVehicle() const {
        cout << "\n--- SEARCH VEHICLE ---" << endl;
        
        string licensePlate;
        cout << "\nEnter License Plate Number: ";
        cin >> licensePlate;

        transform(licensePlate.begin(), licensePlate.end(), licensePlate.begin(), ::toupper);

        auto it = vehicleSlotMap.find(licensePlate);
        if (it == vehicleSlotMap.end()) {
            cout << "\n❌ Vehicle with license plate " << licensePlate << " not found in parking!" << endl;
            return;
        }

        int slotNumber = it->second;
        int slotIndex = slotNumber - 1;

        shared_ptr<Vehicle> vehicle = slots[slotIndex].getParkedVehicle();
        if (vehicle) {
            cout << "\n✅ VEHICLE FOUND!" << endl;
            cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
            cout << "📍 Slot Number: " << slotNumber << endl;
            vehicle->displayInfo();
            cout << "⏱️  Current Duration: " << fixed << setprecision(2) 
                 << vehicle->calculateParkingDuration() << " hours" << endl;
            cout << "💰 Current Fee: ₹" << fixed << setprecision(2) 
                 << vehicle->calculateFee() << endl;
            cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        }
    }

    void displayStatistics() const {
        int totalOccupied = 0;
        int bikeCount = 0, carCount = 0, truckCount = 0;
        double totalCurrentRevenue = 0.0;

        for (const auto& slot : slots) {
            if (slot.getIsOccupied()) {
                totalOccupied++;
                shared_ptr<Vehicle> v = slot.getParkedVehicle();
                if (v) {
                    totalCurrentRevenue += v->calculateFee();
                    string type = v->getVehicleType();
                    if (type == "Bike") bikeCount++;
                    else if (type == "Car") carCount++;
                    else if (type == "Truck") truckCount++;
                }
            }
        }

        double totalHistoricalRevenue = 0.0;
        for (const auto& record : parkingHistory) {
            totalHistoricalRevenue += record.fee;
        }

        cout << "\n╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║              PARKING STATISTICS                       ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\n";
        cout << "📊 CURRENT STATUS:" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "   Total Slots: " << totalSlots << endl;
        cout << "   Occupied Slots: " << totalOccupied << endl;
        cout << "   Available Slots: " << (totalSlots - totalOccupied) << endl;
        cout << "   Occupancy Rate: " << fixed << setprecision(1) 
             << (totalOccupied * 100.0 / totalSlots) << "%" << endl;
        cout << "\n🚗 VEHICLE BREAKDOWN:" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "   Bikes: " << bikeCount << endl;
        cout << "   Cars: " << carCount << endl;
        cout << "   Trucks: " << truckCount << endl;
        cout << "\n💰 REVENUE:" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "   Current Parked (Potential): ₹" << fixed << setprecision(2) 
             << totalCurrentRevenue << endl;
        cout << "   Total Collected (History): ₹" << fixed << setprecision(2) 
             << totalHistoricalRevenue << endl;
        cout << "   Grand Total: ₹" << fixed << setprecision(2) 
             << (totalCurrentRevenue + totalHistoricalRevenue) << endl;
        cout << "\n📜 HISTORY:" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "   Total Completed Parkings: " << parkingHistory.size() << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
    }

    void displayParkingHistory() const {
        cout << "\n╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║              PARKING HISTORY                          ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\n";

        if (parkingHistory.empty()) {
            cout << "📭 No parking history available yet." << endl;
            return;
        }

        cout << left << setw(15) << "License Plate" 
             << setw(10) << "Type" 
             << setw(12) << "Duration"
             << setw(12) << "Fee" << endl;
        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;

        double totalRevenue = 0.0;
        for (const auto& record : parkingHistory) {
            record.display();
            totalRevenue += record.fee;
        }

        cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
        cout << "💰 Total Revenue Collected: ₹" << fixed << setprecision(2) 
             << totalRevenue << endl;
        cout << "📊 Total Vehicles Served: " << parkingHistory.size() << endl;
    }

    void displayFeeRates() const {
        cout << "\n╔═══════════════════════════════════════════════════════╗" << endl;
        cout << "║              PARKING FEE RATES                        ║" << endl;
        cout << "╚═══════════════════════════════════════════════════════╝" << endl;
        cout << "\n";
        cout << "🏍️  Bike:  ₹5/hour" << endl;
        cout << "🚗 Car:   ₹10/hour" << endl;
        cout << "🚚 Truck: ₹20/hour" << endl;
        cout << "\n📝 Note: Minimum charge is for 1 hour." << endl;
        cout << "         Additional time is calculated proportionally." << endl;
    }
};

// ==================== MAIN FUNCTION ====================
int main() {
    const int TOTAL_SLOTS = 20;
    ParkingSystem parkingSystem(TOTAL_SLOTS);

    parkingSystem.displayWelcomeBanner();

    int choice;
    bool running = true;

    while (running) {
        parkingSystem.displayMenu();
        cin >> choice;

        // Clear input buffer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                parkingSystem.parkVehicle();
                break;
            case 2:
                parkingSystem.removeVehicle();
                break;
            case 3:
                parkingSystem.displayAllSlots();
                break;
            case 4:
                parkingSystem.searchVehicle();
                break;
            case 5:
                parkingSystem.displayStatistics();
                break;
            case 6:
                parkingSystem.displayParkingHistory();
                break;
            case 7:
                parkingSystem.displayFeeRates();
                break;
            case 8:
                cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
                cout << "👋 Thank you for using the Parking System!" << endl;
                cout << "   Have a great day!" << endl;
                cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
                running = false;
                break;
            default:
                cout << "\n❌ Invalid choice! Please enter a number between 1 and 8." << endl;
        }

        if (running) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
    }

    return 0;
}
