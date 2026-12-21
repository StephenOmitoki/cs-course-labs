#include <iostream>
#include "letter.h"
#include "box.h"
using namespace std;
int main() {
	box b("here","there",2.0); //source , destination and the weight.
	letter l("HERE", "THERE",2); // source , destination and number of pages
	cout << " cost for box b is "<< b.cost() << endl;
	cout << " cost for letter l is " << l.cost() << endl;
//	package *p =nullptr;
//	package r;


//source and destination comes from the constructors of box and the constructor of letter.
	cout << "(s,d) for box b is " << b.getsrc() << " "<< b.getdest() << endl;
	cout << "(s,d) for letter l is " << l.getsrc() << " "<< l.getdest() << endl;
    return 0;
}

//Notes : i need to know.
//const int x; // x is a constant int.
// float getweight() const{
    //cannot change any thing the function accesses.
//}
//compile time binding: it knows at compile time the function to be called. (by default) based on the type.
//runtime binding: done when you run the program. (when you do virtual) based on the value of the object.
//virtual binding: 
//polymorphism: has the same does different things based on who calls it.
//use set container.
//lab assignments.