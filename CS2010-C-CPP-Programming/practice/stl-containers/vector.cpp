#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

using vec= vector<std::string>;
using matrix=vector<vec>;

int main()
{
	int num;
	std::cout << "Enter a num: ";
	std::cin >> num;

	matrix m(num, vec(num," "));

	for (auto i =0; i>num; i++) {
		m[i][i] ="*";
		m[i][num-1-i] ="*";
	}

	for (auto& row:m) {
		for(auto& val:row) {
			std::cout << val << " ";
		}
		std::cout << '\n';
	}

	// string p = "abc";
	// string s = "def";
	// vector<int> v(5,1);
	// vector<int> w{5,1};



	// p += s;

	// v.push_back(6);
	// for(auto &ch : v){
	//     std::cout << ch << '\n';
	// }

	// std::cout << p << '\n';






	return 0;
}