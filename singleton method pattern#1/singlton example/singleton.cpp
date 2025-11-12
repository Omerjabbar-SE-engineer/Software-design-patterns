#include<iostream>
using namespace std;
class singleton{
private:
static singleton*instance;
 singleton(){
cout<<"singlton created\n";
}
public:

static singleton* getinstance(){
if(instance==nullptr){
    instance=new singleton();
}
return instance;
}
};
singleton* singleton::instance = nullptr;
int main(){
    singleton *s1=singleton::getinstance();
    singleton *s2=singleton::getinstance();
    if(s1==s2){
        cout<<"singleton applies not allowed instances of obj";
    }
    else{
        cout<<"fault in singlton";
    }
}