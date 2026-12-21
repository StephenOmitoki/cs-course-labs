#include <iostream>
#include <queue>
#include <string>

using namespace std;





auto func = [](int a, int b) { return a %5 < b %5;};
auto func1 = [](int a, int b) { return a  > b;};

using PQI = priority_queue<int>;
//using PQI1 = priority_queue<int, decltype(func)>;
using PQS = priority_queue<std::string>;
using PQI2 = priority_queue<int, vector<int>,decltype(func1)>;

int main()
{

    int a[]= {34,2,56,78,6,9,12,1};
    PQI b;
    std::vector<std::string> c{ "a","b","c","hello","theraaaaaae","a","aa"};
    PQS s;
    for ( auto v : a)
        b.push(v);
    while (!b.empty()) {
            cout << b.top() << " ";
            b.pop();
    }
    for ( auto v : c)
        s.push(v);
    while (!s.empty()) {
            cout << s.top() << " ";
            s.pop();
    }

    return 0;
}