/*#include <iostream>
using namespace std;

class base {
int x;
public:
void setx(int n) { x =n;}
void showx() { cout << x << ‘\n’;}
};
class derived : private base {
int y;
public :
void sety(int n){y=n;}
void showy() { cout<< y << ‘\n’;}};
main() {
derived ob;
ob.setx(10); //illegal
ob.sety(20) ; //ok
ob.showx(); //illegal
ob.showy(); //ok
}*/
#include <iostream>
using namespace std;
class base {
private:
int x;
public:
void setx(int n) { x =n;}
void showx() { cout << x << endl;}
};
class derived : private base {
private:
int y;
public :
void setxy(int n,int m) { setx(n);y =m; }
void sety(int n){y=n;}
void showxy() { showx(); cout <<y << endl;}
void showy() { cout<< y << endl;}
};
main() {
derived ob;
// ob.setx(10); //illegal
// ob.sety(20) ; //ok
ob.setxy(10,20);
// ob.showx(); //illegal
ob.showxy();
// ob.showy(); //ok
}
