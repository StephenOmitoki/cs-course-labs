#include <iostream>
#include <vector>
#include <string>
#include <map>

using map = std::map<std::string, int>;
using pair = std::pair<int, int>;
using vec_pair = std::vector<pair>;
using vec_string= std::vector<std::string>;

// pair get_pair() {
// 	return {4, 3};
// }

void count(map &fruits, const vec_string &entry) {
	for (const auto& fruit: entry ) {
		fruits[fruit]++;
	}

}

void printFruits(map &fruits) {
	for (const auto& [fruit, count] : fruits) {
		std::cout << fruit << " : " << count << "\n";
	}
}

int main()
{	/*
	map map1 = {{"Franco", 1}, {"Carlacci",2}};

	for (const auto [k, v]: map1) {
		std::cout << k <<" "<< v << "\n";
	}
	std::cout << std::endl;

	pair pair1 = {8,8};

	auto[k,v] = pair1;

	std::cout<< k << " " << v << "\n";

	std::cout << std::endl;

	vec_pair pair2 = {{2,3}, {6,7}};

	for (const auto [k, v] : pair2) {
		std::cout << k <<" "<< v << "\n";
	}


	   std::cout << std::endl;
	   */
// 	auto result = get_pair();
// 	std::cout << result.first << " " << result.second << "\n";

// 	auto [k,v]= get_pair();
// 	std::cout << k << " " << v << "\n";

// 	vec_pair points;
// 	points.emplace_back(1,2);
// 	points.emplace_back(3,4);

// 	for (const auto [k,v] :points) {
// 		std::cout << k << " " << v << "\n";
// 	}

// 	map scores;
// 	scores["Franklin"] = 90;
// 	scores["Stephen"]= 80;
// 	scores["Ekene"]= 70;


// 	std::cout << "Franklin's score: " << scores["Franklin"] << "\n";

// 	std::cout << std::endl;

// 	for (const auto [entry, score]:scores) {
// 		std::cout << entry << " : " << score << "\n";
// 	}


	map fruits;
	vec_string entry = {"apple", "cherry", "banana", "apple"};

	count(fruits, entry);
	printFruits(fruits);










	return 0;
}