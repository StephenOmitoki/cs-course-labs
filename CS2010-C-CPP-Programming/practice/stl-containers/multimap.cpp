#include <iostream>
#include <map>
#include <vector>
#include <string>

std::vector<std::string> tf = { "hi", "there","hi","hello","hi","hi"};
std::multimap<int,std::string> dict;

std::multimap<int,std::string>::iterator findIt( std::string w) {
 
        for (auto i = dict.begin(); i != dict.end(); i++ ) {
 //        std::cout << w << i->second << '\n';
            if (w == i->second) return i;
        }
        return dict.end();
}
        
int main()
{
    for (auto w : tf) {

            auto t = findIt(w);
            if (t == dict.end()) dict.insert(std::pair{1, w});
            else {
                int count = t->first;
                count++;
                dict.insert(std::pair{count, w});
                dict.erase(t);
            }
    }

    for (auto [value, key ] : dict) 
        std::cout << value << " " << key << '\n';
    
    return 0;
}