#include <iostream>
#include <string>
#include <vector>

using word = std::string;
using dictionary = std::vector<word>;

dictionary d {"he","was","the","best","person"};

size_t findLongest (const dictionary& dict) {
	size_t longest = 0;
	for (const auto& word : dict) {
		if (word.size() > longest) {
			longest = word.size();
		}
	}




	return longest;
}

void printChar(const dictionary& dict, size_t longest) {
	for (size_t i = 0; i < longest; i++) {
		for (const auto& word : dict) {
			std::cout << (word.size() > i ? word[i] : ' ') << ' ';
		}
		std::cout << std::endl;
	}
}


void processDictionary(const dictionary& dict) {
	size_t longest = findLongest(dict);
	printChar(dict, longest);
}



int main () {

	processDictionary(d);



	return 0;
}