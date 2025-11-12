#include <iostream>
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
    Feature* features[10]; // fixed-size array of pointers
    int featureCount;      // how many features are actually added
public:
    Vehicle() : featureCount(0) {}

    virtual ~Vehicle() {
        for (int i = 0; i < featureCount; i++) {
            delete features[i];
        }
    }

    void addFeature(Feature* f) {
        if (featureCount < 10) { // prevent overflow
            features[featureCount++] = f;
        }
    }

    void showFeatures() const {
        for (int i = 0; i < featureCount; i++) {
            cout << " - " << features[i]->getName() << endl;
        }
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


class SUVCreator : public VehicleCreator {
public:
    SUVCreator() {
        vehicle = new SUV();
        createVehicle();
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
    void createVehicle() override {
        vehicle->addFeature(new EngineCapacity("1500cc"));
        vehicle->addFeature(new EcoMode());
    }
};

// -------------------- Client --------------------
int main() {
    VehicleCreator* creators[3]; // fixed-size array of creators
    creators[0] = new SUVCreator();
    creators[1] = new SedanCreator();
    creators[2] = new HatchbackCreator();

    for (int i = 0; i < 3; i++) {
        cout << "\n" << typeid(*creators[i]->getVehicle()).name() << " Features:\n";
        creators[i]->getVehicle()->showFeatures();
    }

    // cleanup
    for (int i = 0; i < 3; i++) {
        delete creators[i]->getVehicle();
        delete creators[i];
    }

    return 0;
}
