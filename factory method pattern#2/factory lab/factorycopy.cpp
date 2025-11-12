// Consider the case of a vehicle manufacturing company that engineers’ different types of
// vehicles, SUV, Sedan, Hatchback etc. The method (Factory method) to engineer each type of
// vehicle would be based on different features,
#include <iostream>
#include <string>
using namespace std;

// this is the prodduct class
class Vehicle {
protected:
    string name;           // vehicle name like SUV, Sedan etc
    string features[10];   // array to store features
    int featureCount;      // how many features are added
public:
    Vehicle(string n) : name(n), featureCount(0) {}

    // we make function to add features manually
    void addFeature(const string& feature) {
        if (featureCount < 10) {
            features[featureCount++] = feature;
        } else {
            cout << "No more space for features!\n";
        }
    }

    // virtual function to show features
    virtual void getFeature() {
        cout << name << " Specifications:\n";
        for (int i = 0; i < featureCount; i++) {
            cout << "- " << features[i] << "\n";
        }
    }

    virtual ~Vehicle() {}
};

// these arev the products
class SUV : public Vehicle {
public:
    //we call parent constructor with name
    SUV() : Vehicle("SUV") {}
};

class Sedan : public Vehicle {
public:
    Sedan() : Vehicle("Sedan") {}
};

class Hatchback : public Vehicle {
public:
    Hatchback() : Vehicle("Hatchback") {}
};

// so these are the factory prevous are products where original thing that we wants 
//but here its manufacture or we can say called but we sippose the factory things not
//be seen by the user he just order 
//this is abstarct factory where virtrual function of creation aclled 
class VehicleFactory {
public:
    virtual Vehicle* createVehicle() = 0;
    virtual ~VehicleFactory() {}
};

// these are Concrete Factories where we acuatrl acceld the vehcile factory 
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
    // we amke the mulktoiple objects stores the returned vehachile here
    VehicleFactory* f1 = new SUVFactory();
    VehicleFactory* f2 = new SedanFactory();
    VehicleFactory* f3 = new HatchbackFactory();

    // SUV example
    Vehicle* v1 = f1->createVehicle();
    v1->addFeature("Engine Capacity: 3000cc");
    v1->addFeature("ABS: Yes");
    v1->addFeature("Cruise Control: Yes");
    v1->addFeature("Hybrid: No");
    v1->addFeature("Eco Mode: Yes");
    v1->addFeature("Push Start: Yes");
    v1->getFeature();
    delete v1;

    // Sedan example
    Vehicle* v2 = f2->createVehicle();
    v2->addFeature("Engine Capacity: 2000cc");
    v2->addFeature("ABS: Yes");
    v2->addFeature("Cruise Control: Yes");
    v2->addFeature("Hybrid: Yes");
    v2->addFeature("Eco Mode: Yes");
    v2->addFeature("Push Start: Yes");
    v2->getFeature();
    delete v2;

    // Hatchback example
    Vehicle* v3 = f3->createVehicle();
    v3->addFeature("Engine Capacity: 1500cc");
    v3->addFeature("ABS: Optional");
    v3->addFeature("Cruise Control: No");
    v3->addFeature("Hybrid: No");
    v3->addFeature("Eco Mode: Yes");
    v3->addFeature("Push Start: No");
    v3->getFeature();
    delete v3;

    // cleanup factories
    delete f1;
    delete f2;
    delete f3;

    return 0;
}
