#include <iostream>
#include <tuple>
#include <string>

std::tuple<int,int,int> stats{0,0,0};
int main()
{
    std::string s = "Hello World";
    for (auto c:s) {
        const int loc = int(c) % 3;
        switch (loc)  {
            case 0 :std::get<0>(stats)++; break;
            case 1 :std::get<1>(stats)++; break;
            case 2 :std::get<2>(stats)++;
        }
    }
    
    std::cout << std::get<0 >(stats) << std::get<1>(stats) << std::get<2>(stats);
         
    return 0;
}