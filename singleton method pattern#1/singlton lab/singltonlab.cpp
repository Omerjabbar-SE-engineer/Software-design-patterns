// Write a program that represents an organizational hierarchy. Consider that there is only one 
// president in this organization. You are supposed to make sure that only one instance of 
// president class is created in this program.
#include<iostream>
using namespace std;
//we define the class
class presdient
{
    //we make the function in private the reason is thats we 
    //want that no one call directly to contrcuor 
private:
static presdient *instance;
presdient(){
    cout<<"created\n";
}
public:
//getval defines as public 
static presdient*getval(){
    //first time its null so new so const call next time its not 
    // null so same value of the isntance will returns
if(instance==nullptr){
    instance=new presdient();
}
return instance;
}
};
//we define this instance otu saide that intillay its 0
presdient *presdient::instance=0;
//mi9ts the main body
int main(){
//both get the value same the reason is singlton trick
    presdient *p1=presdient::getval();
 presdient *p2=presdient::getval();
 if(p1==p2){
    //if comes here means that the singlton is success full 
    cout<<"singlton successful! only one instance of the presedent is created";
 }
 else{
    cout<<"faualt in the singlton";
 }

}
