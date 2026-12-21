#include <iostream>
#include <map>
#include <cctype>
#include <string>

int main()
{

std::map<char,int> m;

for (char ch ='a'; ch <= 'z'; ch++) {
        std::cout<< "<" <<ch << char(toupper(ch)) << ">";
        m[ch] = 0;
        m[char(toupper(ch))] =0;
    }
/*
    std::cout << std::endl;
    for (auto e : m)
        std::cout << e.first << " " << e.second << '\n';
*/     
    std::string s= "hello !!!!!World this is franco typing a long sentence";  
    for (auto c: s)
       if (isalpha(c))
        m[c]++;
        
    std::cout << std::endl;
    for (auto e : m)
        std::cout << e.first << " " << std::string(e.second,'*') << '\n';        
    return 0;
}