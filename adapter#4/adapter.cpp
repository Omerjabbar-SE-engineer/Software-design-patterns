// Consider a real-life example of three pin to two pin power socket adapters

#include<iostream>
using namespace std;
class twopin{
    public:
    virtual void  calls(){
cout<<"two pin socket enter"<<endl;
    }
};
class adaptee{
    public:
    void threepin(){
        cout<<"three pin called"<<endl;
    }
};
class adapter:public twopin{
    public:
    adaptee adp;
    void calls()override{
        cout<<"Adapter called"<<endl;
        adp.threepin();
    }
};
 int main(){
  twopin *tp=new adapter();
  tp->calls();
  delete tp;
  return 0;

 }
