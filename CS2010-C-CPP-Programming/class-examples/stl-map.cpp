#include <iostream>
#include <map>
#include <string>
#include <iterator>

using namespace std;

using D_S = map<string,int>;
using D_I = multimap<int,string>;

struct DICTION {
    D_S _ds;
    D_I _di;
};

int main()
{
    DICTION d;
    string words[] = {"hello","hello","hello","hello","there","franco","hello","franco","a","a","there","there","there"};
    
    for (auto w : words)
            d._ds[w]++;
 
    //  for(auto e : d._ds) 
    //   cout << e.first << " " << e.second << endl;
    // cout << "-------------------------------\n" ;     
    
    for(auto e : d._ds) {
       cout << e.first << " " << e.second << endl;
       d._di.insert(pair(e.second,e.first));
    }
    
     for(auto e : d._di) 
       cout << e.first << " " << e.second << endl;
       
    auto [lb,ub] = d._di.equal_range(2);
    cout << "*****************\n";
    
    for (auto i=lb; i != ub;i++)
        cout << (*i).first << " " << i->second << endl;
        
    cout << "---" << distance(lb,ub) << endl;
    return 0;
}
