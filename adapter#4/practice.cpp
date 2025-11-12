// Example of Adapter Design Pattern: converting a three-pin socket to a two-pin interface

#include <iostream>
using namespace std;

// Target class (expected interface)
class TwoPin {
public:
    virtual void call() {
        cout << "Two-pin socket connected" << endl;
    }
    virtual ~TwoPin() = default; // good practice for base classes
};

// Adaptee class (incompatible interface)
class Adaptee {
public:
    void threePin() {
        cout << "Three-pin plug connected" << endl;
    }
};

// Adapter class (makes Adaptee compatible with TwoPin)
class Adapter : public TwoPin {
private:
    Adaptee adp; // composition relationship
public:
    void call() override {
        cout << "Adapter in use" << endl;
        adp.threePin(); // delegate call to adaptee
    }
};

// Client code
int main() {
    TwoPin* tp = new Adapter(); // Adapter behaves like a TwoPin
    tp->call();                 // Calls Adapter, which internally calls Adaptee
    delete tp;
    return 0;
}
