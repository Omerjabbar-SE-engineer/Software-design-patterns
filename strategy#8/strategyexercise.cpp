#include <iostream>
#include <vector>
using namespace std;

class Strategy {
public:
    virtual void execute(vector<int>& data) = 0; 
    virtual ~Strategy() {}
};

class BubbleSort : public Strategy {
public:
    void execute(vector<int>& data) override {
        int n = data.size();
        for(int i = 0; i < n-1; ++i) {
            for(int j = 0; j < n-i-1; ++j) {
                if(data[j] > data[j+1])
                    swap(data[j], data[j+1]);
            }
        }
        cout << "Bubble Sort Result: ";
        for(int num : data) cout << num << " ";
        cout << endl;
    }
};

class InsertionSort : public Strategy {
public:
    void execute(vector<int>& data) override {
        int n = data.size();
        for(int i = 1; i < n; ++i) {
            int key = data[i];
            int j = i - 1;
            while(j >= 0 && data[j] > key) {
                data[j+1] = data[j];
                j--;
            }
            data[j+1] = key;
        }
        cout << "Insertion Sort Result: ";
        for(int num : data) cout << num << " ";
        cout << endl;
    }
};

class SelectionSort : public Strategy {
public:
    void execute(vector<int>& data) override {
        int n = data.size();
        for(int i = 0; i < n-1; ++i) {
            int minIndex = i;
            for(int j = i+1; j < n; ++j) {
                if(data[j] < data[minIndex])
                    minIndex = j;
            }
            swap(data[i], data[minIndex]);
        }
        cout << "Selection Sort Result: ";
        for(int num : data) cout << num << " ";
        cout << endl;
    }
};


class Context {
private:
    Strategy* strategy;
public:
    Context(Strategy* s) : strategy(s) {}
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy(vector<int>& data) {
        if(strategy)
            strategy->execute(data);
    }
};

int main() {
    vector<int> data1 = {5, 2, 9, 1, 5, 6};
    vector<int> data2 = data1;
    vector<int> data3 = data1; 

  
    Context* context = new Context(new BubbleSort());
    context->executeStrategy(data1);

    context->setStrategy(new InsertionSort());
    context->executeStrategy(data2);

    context->setStrategy(new SelectionSort());
    context->executeStrategy(data3);

    delete context;
    return 0;
}
