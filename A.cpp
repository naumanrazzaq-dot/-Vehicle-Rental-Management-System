#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class RentalTerms {
private:
    int days;
    double baseRatePerDay;
    double insuranceFee;

public:
    RentalTerms() : days(1), baseRatePerDay(0.0), insuranceFee(0.0) {}

    RentalTerms(int rentalDays, double rate, double insurance)
        : days(rentalDays), baseRatePerDay(rate), insuranceFee(insurance) {}

    int getDays() const { return days; }
    double getSubtotal() const { return (days * baseRatePerDay) + insuranceFee; }
};

class Customer {
private:
    int customerId;
    string name;
    string licenseNo;

public:
    Customer() : customerId(0), name("Unknown"), licenseNo("N/A") {}

    Customer(int id, const string& custName, const string& license)
        : customerId(id), name(custName), licenseNo(license) {}

    int getId() const { return customerId; }
    string getName() const { return name; }
    string getLicense() const { return licenseNo; }
};

class Vehicle {
protected:
    int vehicleId;
    string plateNumber;
    string model;
    bool rented;

public:
    static int totalVehicles;

    Vehicle() : vehicleId(0), plateNumber("N/A"), model("Unknown"), rented(false) {
        totalVehicles++;
    }

    Vehicle(int id, const string& plate, const string& modelName)
        : vehicleId(id), plateNumber(plate), model(modelName), rented(false) {
        totalVehicles++;
    }

    virtual ~Vehicle() {
        totalVehicles--;
    }

    int getId() const { return vehicleId; }
    string getPlate() const { return plateNumber; }
    string getModel() const { return model; }
    bool isRented() const { return rented; }
    void setRented(bool status) { rented = status; }

    virtual string getType() const = 0;
    virtual double calculateCharge(int days) const = 0;
    virtual string serialize() const = 0;

    virtual void display() const {
        cout << "VID: " << vehicleId
             << " | Type: " << getType()
             << " | Plate: " << plateNumber
             << " | Model: " << model
             << " | Status: " << (rented ? "Rented" : "Available") << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
private:
    int seats;

public:
    Car(int id, const string& plate, const string& modelName, int seatCount)
        : Vehicle(id, plate, modelName), seats(seatCount) {}

    string getType() const override { return "Car"; }

    double calculateCharge(int days) const override {
        return days * 4500.0;
    }

    string serialize() const override {
        return "CAR|" + to_string(vehicleId) + "|" + plateNumber + "|" + model + "|" +
               to_string(rented ? 1 : 0) + "|" + to_string(seats);
    }
};

class Bike : public Vehicle {
private:
    int engineCc;

public:
    Bike(int id, const string& plate, const string& modelName, int cc)
        : Vehicle(id, plate, modelName), engineCc(cc) {}

    string getType() const override { return "Bike"; }

    double calculateCharge(int days) const override {
        return days * 1200.0;
    }

    string serialize() const override {
        return "BIKE|" + to_string(vehicleId) + "|" + plateNumber + "|" + model + "|" +
               to_string(rented ? 1 : 0) + "|" + to_string(engineCc);
    }
};

class Van : public Vehicle {
private:
    double cargoCapacityKg;

public:
    Van(int id, const string& plate, const string& modelName, double cargoKg)
        : Vehicle(id, plate, modelName), cargoCapacityKg(cargoKg) {}

    string getType() const override { return "Van"; }

    double calculateCharge(int days) const override {
        return days * 7500.0;
    }

    string serialize() const override {
        return "VAN|" + to_string(vehicleId) + "|" + plateNumber + "|" + model + "|" +
               to_string(rented ? 1 : 0) + "|" + to_string(cargoCapacityKg);
    }
};

class Rental {
private:
    int rentalId;
    RentalTerms terms;      // Composition: owned by Rental
    Customer* customer;     // Aggregation
    Vehicle* vehicle;       // Aggregation
    double totalCharge;
    bool returned;

public:
    static int totalRentals;

    Rental()
        : rentalId(0), customer(nullptr), vehicle(nullptr), totalCharge(0.0), returned(false) {
        totalRentals++;
    }

    Rental(int id, const RentalTerms& rTerms, Customer* cust, Vehicle* veh)
        : rentalId(id), terms(rTerms), customer(cust), vehicle(veh), returned(false) {
        totalRentals++;
        double rate = (vehicle != nullptr) ? (vehicle->calculateCharge(terms.getDays()) / terms.getDays()) : 0.0;
        terms = RentalTerms(rTerms.getDays(), rate, 500.0);
        totalCharge = terms.getSubtotal();
        if (vehicle != nullptr) {
            vehicle->setRented(true);
        }
    }

    ~Rental() {
        totalRentals--;
    }

    int getId() const { return rentalId; }
    double getTotalCharge() const { return totalCharge; }
    bool isReturned() const { return returned; }

    void markReturned() {
        returned = true;
        if (vehicle != nullptr) {
            vehicle->setRented(false);
        }
    }

    void display() const {
        cout << "Rental #" << rentalId
             << " | Customer: " << (customer ? customer->getName() : "N/A")
             << " | Vehicle: " << (vehicle ? vehicle->getPlate() : "N/A")
             << " | Days: " << terms.getDays()
             << " | Total: " << fixed << setprecision(2) << totalCharge
             << " | Status: " << (returned ? "Returned" : "Active") << endl;
    }
};

int Rental::totalRentals = 0;

class RentalAgency {
private:
    static const int MAX_CUSTOMERS = 50;
    static const int MAX_VEHICLES = 50;
    static const int MAX_RENTALS = 100;

    Customer customers[MAX_CUSTOMERS];
    int customerCount;

    Vehicle* vehicles[MAX_VEHICLES];
    int vehicleCount;

    Rental rentals[MAX_RENTALS];
    int rentalCount;

    int findVehicleIndex(int id) const {
        for (int i = 0; i < vehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    Customer* findCustomer(int id) {
        for (int i = 0; i < customerCount; i++) {
            if (customers[i].getId() == id) {
                return &customers[i];
            }
        }
        return nullptr;
    }

    int readInt(const string& prompt) const {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid integer.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    double readDouble(const string& prompt) const {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

public:
    RentalAgency() : customerCount(0), vehicleCount(0), rentalCount(0) {
        customers[customerCount++] = Customer(1, "Hamza Raza", "LHR-88412");
        customers[customerCount++] = Customer(2, "Ayesha Noor", "LHR-55109");
    }

    ~RentalAgency() {
        for (int i = 0; i < vehicleCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
    }

    void addVehicle() {
        if (vehicleCount >= MAX_VEHICLES) {
            cout << "Fleet capacity reached.\n";
            return;
        }

        int id = readInt("Vehicle ID: ");
        if (id <= 0 || findVehicleIndex(id) != -1) {
            cout << "Invalid or duplicate Vehicle ID.\n";
            return;
        }

        string plate, model;
        cout << "Plate Number: ";
        getline(cin, plate);
        cout << "Model: ";
        getline(cin, model);

        cout << "1. Car  2. Bike  3. Van\n";
        int type = readInt("Choice: ");

        if (type == 1) {
            int seats = readInt("Seats: ");
            if (seats <= 0) {
                cout << "Seats must be positive.\n";
                return;
            }
            vehicles[vehicleCount++] = new Car(id, plate, model, seats);
        } else if (type == 2) {
            int cc = readInt("Engine CC: ");
            if (cc <= 0) {
                cout << "CC must be positive.\n";
                return;
            }
            vehicles[vehicleCount++] = new Bike(id, plate, model, cc);
        } else if (type == 3) {
            double cargo = readDouble("Cargo Capacity (kg): ");
            if (cargo <= 0) {
                cout << "Cargo capacity must be positive.\n";
                return;
            }
            vehicles[vehicleCount++] = new Van(id, plate, model, cargo);
        } else {
            cout << "Invalid type.\n";
            return;
        }

        cout << "Vehicle registered.\n";
    }

    void listVehicles() const {
        if (vehicleCount == 0) {
            cout << "No vehicles available.\n";
            return;
        }
        for (int i = 0; i < vehicleCount; i++) {
            vehicles[i]->display();
        }
    }

    void rentVehicle() {
        if (rentalCount >= MAX_RENTALS) {
            cout << "Rental log full.\n";
            return;
        }

        int rentalId = readInt("Rental ID: ");
        int custId = readInt("Customer ID: ");
        int vehId = readInt("Vehicle ID: ");
        int days = readInt("Rental Days: ");

        Customer* cust = findCustomer(custId);
        int vIdx = findVehicleIndex(vehId);

        if (cust == nullptr || vIdx == -1 || days <= 0) {
            cout << "Invalid customer, vehicle, or day count.\n";
            return;
        }

        if (vehicles[vIdx]->isRented()) {
            cout << "Vehicle is already rented.\n";
            return;
        }

        RentalTerms terms(days, 0.0, 500.0);
        rentals[rentalCount++] = Rental(rentalId, terms, cust, vehicles[vIdx]);
        cout << "Vehicle rented.\n";
    }

    void returnVehicle() {
        int rentalId = readInt("Enter Rental ID to return: ");
        for (int i = 0; i < rentalCount; i++) {
            if (rentals[i].getId() == rentalId) {
                rentals[i].markReturned();
                cout << "Vehicle returned.\n";
                return;
            }
        }
        cout << "Rental not found.\n";
    }

    void listRentals() const {
        if (rentalCount == 0) {
            cout << "No rental records found.\n";
            return;
        }
        for (int i = 0; i < rentalCount; i++) {
            rentals[i].display();
        }
    }

    void saveFleet(const string& filename = "rental_fleet.txt") const {
        ofstream out(filename.c_str());
        if (!out) {
            cout << "Failed to open file.\n";
            return;
        }
        out << vehicleCount << "\n";
        for (int i = 0; i < vehicleCount; i++) {
            out << vehicles[i]->serialize() << "\n";
        }
        out.close();
        cout << "Saved to " << filename << ".\n";
    }

    void loadFleet(const string& filename = "rental_fleet.txt") {
        ifstream in(filename.c_str());
        if (!in) return;

        for (int i = 0; i < vehicleCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
        vehicleCount = 0;

        int count = 0;
        if (!(in >> count)) return;
        in.ignore(10000, '\n');

        for (int i = 0; i < count && vehicleCount < MAX_VEHICLES; i++) {
            string line;
            if (!getline(in, line)) break;

            string parts[6];
            int idx = 0;
            string cur = "";
            for (size_t c = 0; c < line.size(); c++) {
                if (line[c] == '|') {
                    if (idx < 6) parts[idx++] = cur;
                    cur = "";
                } else {
                    cur += line[c];
                }
            }
            if (idx < 6) parts[idx] = cur;

            string type = parts[0];
            int id = stoi(parts[1]);
            string plate = parts[2];
            string model = parts[3];
            bool status = (stoi(parts[4]) == 1);

            Vehicle* v = nullptr;
            if (type == "CAR") v = new Car(id, plate, model, stoi(parts[5]));
            else if (type == "BIKE") v = new Bike(id, plate, model, stoi(parts[5]));
            else if (type == "VAN") v = new Van(id, plate, model, stod(parts[5]));

            if (v != nullptr) {
                v->setRented(status);
                vehicles[vehicleCount++] = v;
            }
        }
        in.close();
    }

    void run() {
        loadFleet();
        while (true) {
            cout << "\n1. Register Vehicle\n"
                 << "2. List Vehicles\n"
                 << "3. Rent Vehicle\n"
                 << "4. Return Vehicle\n"
                 << "5. List Rentals\n"
                 << "6. Save Fleet\n"
                 << "0. Exit\n";
            int choice = readInt("Choice: ");

            if (choice == 1) addVehicle();
            else if (choice == 2) listVehicles();
            else if (choice == 3) rentVehicle();
            else if (choice == 4) returnVehicle();
            else if (choice == 5) listRentals();
            else if (choice == 6) saveFleet();
            else if (choice == 0) {
                saveFleet();
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    RentalAgency agency;
    agency.run();
    return 0;
}
