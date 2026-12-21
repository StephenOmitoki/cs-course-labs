#include <iostream>
#include <vector>
#include <utility>  // for std::pair

int main() {
    using pairInt = std::pair<int, int>;
    using pairs = std::vector<pairInt>;

    pairs v;

    // Add pairs
    v.push_back({1, 10});
    v.push_back({2, 20});
    v.push_back({3, 30});

    std::cout << "Initial vector of pairs:\n";
    for (int i = 0; i < v.size(); i++)
        std::cout << "(" << v[i].first << "," << v[i].second << ") ";
    std::cout << "\n\n";

    // Access front and back
    std::cout << "Front: (" << v.front().first << "," << v.front().second << ")\n";
    std::cout << "Back: (" << v.back().first << "," << v.back().second << ")\n\n";

    // Modify using v.back()
    v.back().first = 99;
    v.back().second = 100;
    std::cout << "After modifying last pair:\n";
    for (auto &p : v)
        std::cout << "(" << p.first << "," << p.second << ") ";
    std::cout << "\n\n";

    // Insert and erase
    v.insert(v.begin() + 1, {5, 50});
    std::cout << "After insert at position 1:\n";
    for (auto &p : v)
        std::cout << "(" << p.first << "," << p.second << ") ";
    std::cout << "\n";

    v.erase(v.begin() + 2);
    std::cout << "After erase at position 2:\n";
    for (auto &p : v)
        std::cout << "(" << p.first << "," << p.second << ") ";
    std::cout << "\n\n";

    // Resize and push_back more
    v.resize(5, {0, 0});
    std::cout << "After resize(5,{0,0}):\n";
    for (auto &p : v)
        std::cout << "(" << p.first << "," << p.second << ") ";
    std::cout << "\n\n";

    // Pointer to pair example
    pairInt *ptr = &v[0];
    std::cout << "Pointer to first pair -> (" << ptr->first << "," << ptr->second << ")\n\n";

    // Nested loop (vector of pairs)
    std::cout << "Loop using iterator:\n";
    for (pairs::iterator it = v.begin(); it != v.end(); ++it)
        std::cout << "(" << it->first << "," << it->second << ") ";
    std::cout << "\n";

    // Accessing using reference
    pairInt &ref = v.front();
    ref.first = 111;
    std::cout << "\nModified front through reference -> (" 
              << v.front().first << "," << v.front().second << ")\n";
}
