
// Consider the example of a computer system that has many subsystems working inside it, i.e.,
// CPU, Hard Disk/SSD, RAM. Design a class Computer that works as Façade and interacts with
// subsystems. Demonstrate the system Bootup and Shutdown.
#include <iostream>
using namespace std;
// this is multiple subsystems
class cpu
{
public:
    void cpufun()
    {
        cout << " corei7 have A|i cpu\n";
    }
};
class harddisk
{
public:
    void hardfun()
    {
        cout << " corei7 have volitile harddisk\n";
    }
};
class Ram
{
public:
    void ramfun()
    {
        cout << " corei7 have 16 GB ram \n ";
    }
};
class monitor
{
public:
    void monfun()
    {
        cout << " corei7 have 1920*2110 monitor \n";
    }
};
// this is facade means that only user call this all sub systems define in it
class facade
{
private:
    cpu c1;
    harddisk d1;
    Ram r1;
    monitor m1;

public:
    void get_compfun()
    {
        c1.cpufun();
        d1.hardfun();
        r1.ramfun();
        m1.monfun();
    }
};
// this is the user tqhat calls the facde lest see
int main()
{
    facade f1;
    cout << "wanta computer functionality call the facade and see magic" << endl;
    f1.get_compfun();
    return 0;
}