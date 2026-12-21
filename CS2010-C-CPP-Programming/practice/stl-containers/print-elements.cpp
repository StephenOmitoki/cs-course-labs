#include <iostream>
#include <vector>

using elem = std::vector<int>;

void printElem(elem &v) {
	std::cout<<"{";
	bool first = true;
	for(auto &i:v) {
		if(!first) std::cout << ",";
		std::cout << i;
		first = false;

	}
	std::cout <<"}";
}

int main()
{
	elem v = {1,2,45,90};
	printElem(v);

	return 0;
}