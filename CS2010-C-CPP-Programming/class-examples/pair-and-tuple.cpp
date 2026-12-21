#include <iostream>
#include <utility>      // std::pair, std::make_pair
#include <string>       // std::string
#include <iostream>     // std::cout
#include <vector>
#include <tuple>        // std::tuple, std::get, std::tie, std::ignore

using namespace std;
//
// structs will provide an alternative to these
//
using INFO = tuple<string,double,int>;
using ENTRY = pair <string,INFO>;
using CLASSLIST = vector<ENTRY>;



int main()
{
    CLASSLIST cs2010 = {
            make_pair("franco carlacci", make_tuple("c422",23.45,4)),
             make_pair("jim smith",make_tuple("g111",3.45,2))
    };  
    
    auto &[start,size] = cs2010[0];   
    cout << start  << "  "
//         << size  
         << endl;
    start += " V2 ";

    for (auto s : cs2010) {
            cout << s.first << "  " 
                 << get<0>(s.second) << "  "
                 << get<1>(s.second) << "  "
                 << get<2>(s.second)  <<endl;
    }
        for (auto s : cs2010) {
             string room;
             double balance;
             int gpa;
             tie(room,balance,gpa) = s.second;
             cout << s.first << "  " 
                  << room << "  "
                  << balance << "  "
                  << gpa  <<endl;
}
    
    return 0;
}


