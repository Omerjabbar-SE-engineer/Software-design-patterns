
#include <iostream>
using namespace std;

class pizzaBase {
public:
    virtual string get_pizza() = 0;
    virtual ~pizzaBase() = default;
};

class pizza : public pizzaBase {
public:
    string get_pizza() override {
        return "Pizza";
    }
};

class decorator : public pizzaBase {
protected:
    pizzaBase* p1;
public:
    decorator(pizzaBase* p) {
        this->p1 = p;
    }
};

class topping : public decorator {
public:
    topping(pizzaBase* p) : decorator(p) {}
    string get_pizza() override {
        return p1->get_pizza() + " with Topping\n";
    }
};

class chicken : public decorator {
public:
    chicken(pizzaBase* p) : decorator(p) {}
    string get_pizza() override {
        return p1->get_pizza() + " with Chicken\n";
    }
};

class tandoori : public decorator {
public:
    tandoori(pizzaBase* p) : decorator(p) {}
    string get_pizza() override {
        return p1->get_pizza() + " with Tandoori Flavour\n";
    }
};

int main() {

    pizzaBase* p = new pizza();
    pizzaBase* t = new topping(p);
    pizzaBase* c = new chicken(t);
    pizzaBase* tan = new tandoori(c);
          cout << tan->get_pizza();
    delete tan;
    delete c;
    delete t;
    delete p;
}
