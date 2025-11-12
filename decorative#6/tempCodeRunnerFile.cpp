// Consider the real-life example of Decorator design pattern as 
// Pizza with different decorative toppings, i.e., chicken barbeque
// , grilled chicken, tandoori etc.


#include<iostream>
using namespace std;
//the person cdlass that have the virtual functio n of get pizaa
class person{
    public:
    virtual string get_pizza()=0;
       virtual ~person() = default;
};
//pizza class inherits it just and over ride function that jsut retur n the pizza no deco9rator needs here
class pizza:public person{
    public:
    string get_pizza() override{ 
return "pizza";
    }
};
//now we use decorator to chnage the original occursnce pizza  and define and make is and has realttion ship
//and constructor fofr recursion

class decorator:public  person{
    public:
    person *p1;
decorator(person *p){
this->p1=p;
}
};
//this is first concrete decorator that have the constructor that have the reference
class topping: public decorator{

public:
   topping(person* p) : decorator(p) {}

string get_pizza()override{
    return p1->get_pizza()+"with topping \n";
}
};

class chicken: public decorator{

public:
chicken(person* p) : decorator(p){}
string get_pizza()override{
    return p1->get_pizza()+"with chicken \n";
}
};

class tandori: public decorator{

public:
tandori(person* p) : decorator(p){}
string get_pizza()override{
    return p1->get_pizza()+"with tandori flavour \n";
}
};

int main(){
//so we make the ponters of every decortaor that we wants and stores the adress odf the next that it call next first
    person* p = new pizza();            
    person* t = new topping(p);           
    person* c = new chicken(t);           
    person* tan = new tandori(c);  
    //when it calls the real recursiveness occuure evry poniter points out  jnext that takes this first and that 
    //we made the decorator     

    cout << tan->get_pizza(); 
}