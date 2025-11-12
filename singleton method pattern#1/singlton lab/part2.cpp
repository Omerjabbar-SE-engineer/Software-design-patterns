// Extending the program in exercise#1, consider that there are four directors in this 
// organization. You are supposed to make sure that four instances of directors (starting from 
// 1 to 4) are created.
#include <iostream>
using namespace std;
class director
{
private:\
//we make 4 intances as question says 
    static director *instance[4];
    static int count;
    //make privatre const taht not access out side 
    director(int x)
    {
        cout << "director"<<x<<"is created\n";
    }

public:
    static director *getval()
    {
        //we make logic that 4 time sti runs if more then show message as singlton
    if(count<4){
        if(instance[count]==nullptr){
        instance[count]=new director(count+1);
        }
        count ++;
        return instance[count-1];
        
    }
    else{
        cout<<"no more instance allowed";
    }

    }
};
//we make the 4 directors a snull ptr due to if any more created and not full fill the 
//defination nof the condtions and get dismissed 
director* director::instance[4] = { nullptr, nullptr, nullptr, nullptr };
int director ::count=0;

//main defgine here
int main()
{

    director *d1 = director::getval();
    director *d2 =director::getval();
    director *d3 = director::getval();
    director *d4 =director::getval();
    director *d5 =director::getval();
    if (d5==nullptr)
    {

        cout << "singlton successful! only 4instance of the director is created";
    }
 
}
