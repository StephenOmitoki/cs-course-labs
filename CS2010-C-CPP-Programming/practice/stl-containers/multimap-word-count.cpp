#include <iostream>
#include <vector>
#include <map>
#include <string>

using WordList = std::vector <std::string>;
using WordCountMap = std::multimap<int, std::string>;

WordList tf = {"stephen","omitoki","omitoks","foyinsola","foyin","steven","stephen"};
WordCountMap dict;

WordCountMap::iterator findIt(WordCountMap& dict, std::string w) {
	for (auto i = dict.begin(); i != dict.end(); i++) {
		if (w == i-> second) return i;

	}
	return dict.end();
}

void countWords(WordCountMap& dict, const WordList& tf) {
	for(auto w: tf) {
		auto t = findIt(dict, w);
		if (t == dict.end()) {
			dict.insert(std::pair{1,w});
		} else {
			int count = t -> first;
			count++;
			dict.insert(std::pair{count, w});
			dict.erase(t);
		}
	}
}

int main() {
	countWords(dict, tf);

	for(auto [key, value]: dict) {
		std::cout << key << " " << value << "\n";
	}

	return 0;
}