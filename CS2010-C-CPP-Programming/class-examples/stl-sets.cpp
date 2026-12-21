#include <iostream>
#include <set>
#include <string>
#include <array>

using namespace std;

struct ENTRY {
    string _w;
     mutable int _f;  // normally can't change elements of sets (const) but mutable removes const qualification from parameters 
};

auto SortP = [] (ENTRY w, ENTRY v) -> bool { return w._w < v._w;};

using SET = set<int>;
using DICT = set <ENTRY, decltype(SortP)>;


int main()
{
    DICT s;

    
    string words[] = {"hello","hello","hello","hello","there","franco","hello","franco","a","a","there","there","there"};
    array<int,10> vec ={1,2,9,7,8,34,-5,9,2,1};
    
    SET num{vec.begin(),vec.end()};
    
    for ( auto w : words) {
        auto ret = s.insert(ENTRY{w,1});
        if (!ret.second) ((ret.first)->_f)++;  // see struct definition, BTW not the best use of set!!
    } 
    
    for (auto e : s) 
        cout << e._w << "  " <<e._f << endl;
      
    for (auto i : {1,2,3,4,5,67})
        cout << i << " : " << ( num.contains(i) ? "found " : "not found" )<< endl;
    
    for (auto i = num.begin(); i != num.end(); i++) 
        cout << *i << " ";
    cout << endl;
    
    return 0;
}
