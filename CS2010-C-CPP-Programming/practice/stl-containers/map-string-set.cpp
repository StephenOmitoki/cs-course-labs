#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <map>


using vec = std::vector<int>;
using set = std::set<std::string>;
using map = std::map<std::string, int>;
using map_int = std::map<int, int>;
using pair = std::pair<std:: string, int>;
using vec_pair = std::vector<pair>;

map returnMap(map& m, set& s){
    for (const auto& i:s){
        m[i]=i.size();
    }
    return m;
}

void printMap(map& m){
    for (const auto& [k,v]:m){
        std::cout << k << " " << v << std::endl;
    }
    
}

map_int returnSquare(map_int& m_int, vec& v){
    for (auto& number: v){
        m_int[number] = number * number;
    }
    
    return m_int;
}

map pairMap (vec_pair& vp){
    map m(vp.begin(), vp.end());
    
    return m;
}

vec_pair mapVector (map& m){
    vec_pair vp(m.begin(), m.end());
    
    return vp;
    
}
int main()
{
   set s = {"Alice", "Bob", "Charlie"};
   map m1;
   m1 = returnMap(m1,s);
   std::cout << "String length map:\n";
   printMap(m1);
   
   vec v = {1,2,3};
   map_int square;
   square = returnSquare(square, v);
   std::cout << "\nNumber Squares:\n";
   for (const auto& [k,v]: square){
       std::cout << k << " " << v << std::endl;
   }
   
    vec_pair vp = {{"Apple", 1}, {"Banana", 2},{"Cherry", 3}};
    map m2 = pairMap(vp);
    std::cout << "\nFrom vector of pairs: \n";
    printMap(m2);
    
    return 0;
}