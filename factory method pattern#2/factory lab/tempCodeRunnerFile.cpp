#include <iostream>
using namespace std;

// ---------------- Product ----------------
class Vehicle {
public:
    virtual void getFeature() = 0;
    virtual ~Vehicle() {}
};

// ---------------- Concrete Products ----------------
class SUV : public Vehicle {
public:
    void getFeature() override {
        cout << "SUV Specifications:\n";
        cout << "- Engine Capacity: 3000cc\n";
        cout << "- ABS: Yes\n";
        cout << "- Cruise Control: Yes\n";
        cout << "- Hybrid: No\n";
        cout << "- Eco Mode: Yes\n";
        cout << "- Push Start: Yes\n";
    }
};

class Sedan : public Vehicle {
public:
    void getFeature() override {
        cout << "Sedan Specifications:\n";
        cout << "- Engine Capacity: 2000cc\n";
        cout << "- ABS: Yes\n";
        cout << "- Cruise Control: Yes\n";
        cout << "- Hybrid: Yes\n";
        cout << "- Eco Mode: Yes\n";
        cout << "- Push Start: Yes\n";
    }
};

class Hatchback : public Vehicle {
public:
    void getFeature() override {
        cout << "Hatchback Specifications:\n";
        cout << "- Engine Capacity: 1500cc\n";
        cout << "- ABS: Optional\n";
        cout << "- Cruise Control: No\n";
        cout << "- Hybrid: No\n";
        cout << "- Eco Mode: Yes\n";
        cout << "- Push Start: No\n";
    }
};

// ---------------- Factory (Creator) ----------------
class VehicleFactory {
public:
    virtual Vehicle* createVehicle() = 0;
    virtual ~VehicleFactory() {}
};

// ---------------- Concrete Factories ----------------
class SUVFactory : public VehicleFactory {
public:
    Vehicle* createVehicle() override {
        return new SUV();
    }
};

class SedanFactory : public VehicleFactory {
public:
    Vehicle* createVehicle() override {
        return new Sedan();
    }
};

class HatchbackFactory : public VehicleFactory {
public:
    Vehicle* createVehicle() override {
        return new Hatchback();
    }
};

// ---------------- Client ----------------
int main() {
    // Factories
    VehicleFactory* f1 = new SUVFactory();
    VehicleFactory* f2 = new SedanFactory();
    VehicleFactory* f3 = new HatchbackFactory();

    // Create vehicles using factories
    Vehicle* v1 = f1->createVehicle();
    v1->getFeature();
    delete v1;

    Vehicle* v2 = f2->createVehicle();
    v2->getFeature();
    delete v2;

    Vehicle* v3 = f3->createVehicle();
    v3->getFeature();
    delete v3;

    // cleanup factories
    delete f1;
    delete f2;
    delete f3;

    return 0;
}
