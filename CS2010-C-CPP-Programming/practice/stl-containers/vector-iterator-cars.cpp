#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(){
    vector <string> cars = {"Volvo", "BMW", "Ford","Mazda"};
    vector <string>::iterator it;
    
     for (it = cars.begin(); it != cars.end(); ++it){
         cout << *it << "\n";
         
     }
     
     it = cars.begin();
     *it = "Tesla";
     
     for (auto it : cars){
         cout << *it << "\n";
     }
    
    
    
    
    
    return 0;
}