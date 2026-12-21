#include <iostream>
#include "letter.h"
#include "box.h"
#include "colorbox.h"

using namespace std;

int main() {
   box b("here","there",2.0);
   letter l("HERE", "THERE",2);
   colorbox c("nwp","gprc",2.0,34);
   package *p = nullptr;

//   package pack("fred");
//  cout << "(s,d) for package pack is "  << pack.getsrc() << " " << pack.getdest() << endl;
//  cout << "(s,d) for package pack is "  << pack.src<< " " << pack.dest << endl;
//
//   cout << " cost for package pack is " << pack.cost() << endl;
//   p = &pack;
//  cout << " cost for package pack is " << p->cost() << endl;

   cout << " cost for colour box b is " << c.cost() << endl;
   cout << " cost for box b is " << b.cost() << endl;
    p = &b;
   cout << " cost for package b is " << p->cost() << endl;

   cout << " cost for letter l is " << l.cost() << endl;
   p = &l;
   cout << " cost for letter l is " << p->cost() << endl;

   cout << "(s,d) for box b is "  << b.getsrc() << " " << b.getdest() << endl;
   cout << "(s,d) for letter l is " << l.getsrc() << " "  << l.getdest() << endl;
   
   
   
    return 0;
}