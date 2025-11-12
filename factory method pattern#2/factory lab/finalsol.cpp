#include <iostream>
#include <vector>
#include <string>
using namespace std;

// -------------------- Product --------------------
class Feature {
public:
    virtual string getName() const = 0;
    virtual ~Feature() {}
};

class ABS : public Feature {
public: string getName() const override { return "ABS"; } };

class CruiseControl : public Feature {
public: string getName() const override { return "Cruise Control"; } };

class EngineCapacity : public Feature {
    string capacity;
public:
    EngineCapacity(string c) : capacity(c) {}
    string getName() const override { return "Engine Capacity: " + capacity; }
};

class Hybrid : public Feature {
public: string getName() const override { return "Hybrid"; } };

class EcoMode : public Feature {
public: string getName() const override { return "Eco Mode"; } };

class PushStart : public Feature {
public: string getName() const override { return "Push Start"; } };

// -------------------- Abstract Product --------------------
class Vehicle {
protected:
    vector<Feature*> features;
public:
    virtual ~Vehicle() {
        for (auto f : features) delete f;
    }
    void addFeature(Feature* f) { features.push_back(f); }
    void showFeatures() const {
        for (auto f : features)
            cout << " - " << f->getName() << endl;
    }
};

// -------------------- Concrete Products --------------------
class SUV : public Vehicle {};
class Sedan : public Vehicle {};
class Hatchback : public Vehicle {};

// -------------------- Creator --------------------
class VehicleCreator {
protected:
    Vehicle* vehicle;
public:
    Vehicle* getVehicle() { return vehicle; }
    virtual void createVehicle() = 0;
    virtual ~VehicleCreator() {}
};

// -------------------- Concrete Creators --------------------
class SUVCreator : public VehicleCreator {
public:
    SUVCreator() {
        vehicle = new SUV();
        createVehicle(); // factory method called in constructor
    }
    void createVehicle() override {
        vehicle->addFeature(new EngineCapacity("3000cc"));
        vehicle->addFeature(new ABS());
        vehicle->addFeature(new CruiseControl());
        vehicle->addFeature(new EcoMode());
        vehicle->addFeature(new PushStart());
    }
};

class SedanCreator : public VehicleCreator {
public:
    SedanCreator() {
        vehicle = new Sedan();
        createVehicle();
    }
    void createVehicle() override {
        vehicle->addFeature(new EngineCapacity("2000cc"));
        vehicle->addFeature(new ABS());
        vehicle->addFeature(new CruiseControl());
        vehicle->addFeature(new Hybrid());
        vehicle->addFeature(new EcoMode());
        vehicle->addFeature(new PushStart());
    }
};

class HatchbackCreator : public VehicleCreator {
public:
    HatchbackCreator() {
        vehicle = new Hatchback();
        createVehicle();
    }
    void createVehicle>add() override {
        vehicle-Feature(new EngineCapacity("1500cc"));
        vehicle->addFeature(new EcoMode());
        // optional features
    }
};

// -------------------- Client --------------------
int main() {
    vector<VehicleCreator*> creators;
    creators.push_back(new SUVCreator());
    creators.push_back(new SedanCreator());
    creators.push_back(new HatchbackCreator());

    for (auto creator : creators) {
        cout << "\n" << typeid(*creator->getVehicle()).name() << " Features:\n";
        creator->getVehicle()->showFeatures();
    }

    // cleanup
    for (auto creator : creators) {
        delete creator->getVehicle();
        delete creator;
    }
}
