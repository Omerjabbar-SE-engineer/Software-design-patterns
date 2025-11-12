#include<iostream>
#include<vector>
#include<string>
using namespace std;

// Base Component class
class Component {
public:
    string name;
    Component(string x) : name(x) {} 
    virtual void add(Component *c) {}
    virtual void remove(Component *c) {}
    virtual void display(int depth) {}
};

// Leaf class
class leaf : public Component {
public:
    leaf(string x) : Component(x) {}  

    void add(Component *c) override {
        cout << "cannot add this is leaf\n";
    }

    void remove(Component *c) override {
        cout << "cannot remove this is leaf\n";
    }

    void display(int dp) override {
        cout << string(dp, '-') << name << endl;
    }
};

// Composite class
class composite : public Component {
public:
    composite(string y) : Component(y) {}

    vector<Component*> children;

    void add(Component *c) override {
        children.push_back(c);
    }

    void remove(Component* c) override {
        for (auto it = children.begin(); it != children.end(); ++it) {
            if (*it == c) {
                children.erase(it);
                break;
            }
        }
    }

    void display(int dp) override {
        cout << string(dp, '-') << name << endl;
        for (auto component : children) {
            component->display(dp + 2);
        }
    }
};

// Main function
int main() {
    composite *comp = new composite("computer system");
    comp->add(new leaf("harddisk"));
    comp->add(new leaf("ram"));
    comp->add(new leaf("processor"));

    composite *id = new composite("inputdevices");
    id->add(new leaf("mouse"));
    id->add(new leaf("keyboard"));
    comp->add(id);

    leaf* usb = new leaf("usb");
    comp->add(usb);
    comp->remove(usb);  // remove USB leaf

    comp->display(1);

    return 0;
}
