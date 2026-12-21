#include <iostream>

class IntPair{
    public:
           int first;
           int second;
           
           void print() const {
               std::cout << "Pair(" << first << ", " << second << ")\n";
           }
           
           bool isEqual(IntPair a){
               return (first == a.first) && (second == a.second);
           }
};

int main(){
    IntPair p1(1,2);
    IntPair p2(3,4);
    
    std::cout <<"p1: ";
    p1.print();
    
    std::cout <<"p2: ";
    p2.print();
    
    std::cout << "p1 and p1 " << (p1.isEqual(p1) ? "are equal\n" : "are not equal\n");
    std::cout << "p1 and p2 " << (p1.isEqual(p2) ? "are equal\n": "are not equal\n");
    
    
    
    return 0;
}


























// #include <cmath>
// #include <iostream>

// int main(){
//     std::cout << "Enter a number: ";
//     double x;
//     std::cin >> x;
    
//     try{
//         if (x < 0.0) throw "Can not take sqrt of negative number";
        
//         std::cout << "The sqrt of " << x << " is " << std:: sqrt(x) << "\n";
//     }
    
//     catch(const char* exception){
//         std::cerr << "Error: " << exception << "\n";
//     }
    
    
    
// }