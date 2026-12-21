#include <iostream>
#include <map>
#include <cctype>
#include <string>

using map = std::map<char, int>;


void initMap(map& m){
    for (char ch='a'; ch<= 'z'; ch++){
        std::cout << "<" << ch << char(toupper(ch)) << ">";
        m[ch] = 0;
        m[char(toupper(ch))] = 0;
    }
}

void countCharacters(map& m, const std::string& s){
    for (auto c:s){
        if (isalpha(c)){
            m[c]++;
        }
    }
}

void printMap(const map& m){
    for (auto [k,v] : m){
        std::cout << k << " " << std::string(v, '*') << "\n";
    }
    }


int main(){
    map m;
    initMap(m);
    std::cout << std::endl;
    
    
    std:: string s = "I'm going to tweet now, Here we go!";
    countCharacters(m,s);
    
    std::cout << std::endl;
    printMap(m);
}