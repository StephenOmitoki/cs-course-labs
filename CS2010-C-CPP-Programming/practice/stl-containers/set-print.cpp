#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <set>
#include <string>
 
template<typename T>
std::ostream& operator<<(std::ostream& out, const std::set<T>& set)
{
    if (set.empty())
        return out << "{}";
    out << "{ " << *set.begin();
    std::for_each(std::next(set.begin()), set.end(), [&out](const T& element)
    {
        out << ", " << element;
    });
    return out << " }";
}
 
int main()
{
    std::set<int> container{1, 5, 3};
    std::cout << container << '\n';
 
    container.insert(2);
    std::cout << container << '\n';
 
    container.erase(1);
    std::cout << container << "\n\n";
 
    std::set<int> keys{3, 4};
    for (int key : keys)
    {
        if (container.contains(key))
            std::cout << container << " does contain " << key << '\n';
        else
            std::cout <<container << " doesn't contain " << key << '\n';
    }
    std::cout << '\n';
 
    std::string word = "fantasyFoOtballManager2024";
    std::set<char> characters(word.begin(), word.end());
    std::cout << "There are " << characters.size() << " unique characters in "
              << std::quoted(word) << ":\n" << characters << '\n';
}