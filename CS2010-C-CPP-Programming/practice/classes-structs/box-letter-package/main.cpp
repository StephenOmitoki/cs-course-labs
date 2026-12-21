#include <iostream>
#include "letter.h"
#include "box.h"
using namespace std;
void main() {
box b("here","there",2.0);
letter l("HERE", "THERE",2);
cout << " cost for box b is "
<< b.cost() << endl;
cout << " cost for letter l is "
<< l.cost() << endl;
cout << "(s,d) for box b is "
<< b.getsrc() << " "
<< b.getdest() << endl;
cout << "(s,d) for letter l is "
<< l.getsrc() << " "
<< l.getdest() << endl