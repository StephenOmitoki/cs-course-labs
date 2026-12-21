#include <iostream>
#include <set>
#include <string>
#include <array>
#include <iterator>

using namespace std;

struct ENTRY {
    string _w;
    int _f;  // normally can't change elements of sets (const) but mutable removes const qualification from parameters 
};

auto SortP = [] (ENTRY w, ENTRY v) -> bool { return w._w > v._w;};

using SET = multiset<int>;
using DICT = multiset <ENTRY, decltype(SortP)>;


int main()
{
    DICT s;

    
    string words[] = {"hello","hello","hello","hello","there","franco","hello","franco","a","a","there","there","there"};
    array<int,10> vec ={1,2,9,7,8,34,-5,9,2,1};
    
    SET num{vec.begin(),vec.end()};
    
    for ( auto w : words) {
        auto ret = s.insert(ENTRY{w,1});
    } 
    
    string w;
    cout << "Enter word : ";
    cin >> w;
    const auto [lb,ub] = s.equal_range(ENTRY{w,1});
    cout << w << " shows up " << distance(lb,ub) << " times" << endl; //distance part of iterator library
    
    for (auto e : s) 
        cout << e._w << "  " <<e._f << endl;
      
    for (auto i : num)
        cout << i << endl;
        
    return 0;
}




