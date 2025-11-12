// Consider the case of a vehicle manufacturing company that engineers’ different types of
// vehicles, SUV, Sedan, Hatchback etc. The method (Factory method) to engineer each type of
// vehicle would be based on different features,
#include <iostream>
using namespace std;

// this is the prodduct class
class Vehicle {
public:
//we make tehe virtual frunction heer that it can be accessed in inherited classes but not here
    virtual void getFeature() = 0;
    virtual ~Vehicle() {}
};

// these arev the products
class SUV : public Vehicle {
public:
//we overides all the function thats means when we want to call the 
//overrided function wwe called it using the vechile and only those accessed that is called 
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
//simialr as question rfeq 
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
//similar 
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

// so these are the factory prevous are products where original thing that we wants 
//but here its manufacture or we can say called but we sippose the factory things not
//be seen by the user he just order 
//this is abstarct factory where virtrual function of creation aclled 
//the reason is same what we want t create it camn be cretate  and the 
//vehicale not able to use this sfinction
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

    //we created from wahar obejct it creates value storesdd teher
    Vehicle* v1 = f1->createVehicle();
    //simalr returned value features hgowsa 
    //amother main thing wer stores the cerate vehachile in the ibject of the product class
    //so when we call the get5 fature it shes the feature of the sstores object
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
