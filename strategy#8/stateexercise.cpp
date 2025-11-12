#include <iostream>
using namespace std;

class Tool {
public:
    virtual void mouseDown() = 0;  
    virtual ~Tool() {}  
};

class PenTool : public Tool {
public:
    void mouseDown() override {
        cout << "Drawing a line with Pen Tool" << endl;
    }
};

class SelectionTool : public Tool {
public:
    void mouseDown() override {
        cout << "Selecting an area with Selection Tool" << endl;
    }
};

class Cursor {
private:
    Tool* currentTool; 
public:
    Cursor() {
        currentTool = new PenTool();
    }

    void setTool(Tool* tool) {  
        
        currentTool = tool;
    }

    void mouseDown() {
        currentTool->mouseDown();  
    }

    ~Cursor() {
        delete currentTool;
    }
};

int main() {
    Cursor cursor;

    cursor.mouseDown();  

    cursor.setTool(new SelectionTool());  
    cursor.mouseDown();  

    cursor.setTool(new PenTool()); 
    cursor.mouseDown();

    return 0;
}
