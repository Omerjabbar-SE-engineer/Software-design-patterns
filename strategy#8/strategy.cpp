#include <iostream>
using namespace std;

class Strategy {
public:
    virtual int execute(int a, int b) = 0;
    virtual ~Strategy() {}
};

class ConcreteStrategyAdd : public Strategy {
public:
    int execute(int a, int b) override {
        cout << "Called ConcreteStrategyAdd's execute()" << endl;
        return a + b;
    }
};

class ConcreteStrategySubtract : public Strategy {
public:
    int execute(int a, int b) override {
        cout << "Called ConcreteStrategySubtract's execute()" << endl;
        return a - b;
    }
};

class ConcreteStrategyMultiply : public Strategy {
public:
    int execute(int a, int b) override {
        cout << "Called ConcreteStrategyMultiply's execute()" << endl;
        return a * b;
    }
};

class Context {
private:
    Strategy* strategy;

public:
    Context(Strategy* strategy) {
        this->strategy = strategy;
    }

    int executeStrategy(int a, int b) {
        return strategy->execute(a, b);
    }
};

int main() {
    
    Context context(new ConcreteStrategyAdd());
    int resultA = context.executeStrategy(3, 4);
    cout << "Result (Addition): " << resultA << endl;


    context = Context(new ConcreteStrategySubtract());
    int resultB = context.executeStrategy(3, 4);
    cout << "Result (Subtraction): " << resultB << endl;

    context = Context(new ConcreteStrategyMultiply());
    int resultC = context.executeStrategy(3, 4);
    cout << "Result (Multiplication): " << resultC << endl;

    return 0;
}
