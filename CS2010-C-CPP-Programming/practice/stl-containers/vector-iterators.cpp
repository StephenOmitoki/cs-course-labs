#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

using vec = std::vector<int>;
using map = std::map<std::string, int>;

void modifyVec(vec& v){
    for (auto it = v.rbegin(); it != v.rend(); ++it ){
        *it +=10;
    }
}

// void printVec(vec& v){
//     for (const auto& x: v){
//         std::cout << x << " ";
//     } std::cout << std::endl;  
// }

void printVec(vec& v){
    for(auto it = v.begin(); it!= v.end(); ++it){
        std::cout << *it << " " ;
    }std::cout << std::endl;
}



void sortVec(vec& v){
    std::sort(v.begin(), v.end());
}

void findElem(vec& v){
    auto it = std::find(v.begin(), v.end(), 5);
    if (it != v.end()){
        std::cout << "Found 5 at position: " << std::distance(v.begin(), it) <<std::endl;
    } else {
        std::cout << "5 not found" << std::endl;
    }
    }







void printMap(map& m){
    for(auto it = m.begin(); it!= m.end(); ++it){
        std::cout << it-> first << ":"<<it->second << std::endl;
    }
}
int main() {
    vec v = {7,8,53,5,6,8,9,22,111,56};
    map m = {{"Alice", 90} ,{"Bob", 85},{"Charlie", 95}};
    printVec(v);
    printMap(m);
    sortVec(v);
    printVec(v);
    modifyVec(v);
    //modifyMap(m);
    
    //sortVec(v);
    findElem(v);
    printVec(v);
    //printMap(m);
    
    return 0;
}