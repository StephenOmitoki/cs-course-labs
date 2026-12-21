#include <iostream>
#include <vector>
#include <string>

using vec = std::vector<int>;
using vecofvecs = std::vector<std::vector<std::string>>;

int sum_vec (vec &v) {
	int sum=0;
	for (auto it = v.begin(); it!= v.end(); it++) {
		sum += *it;
	}

	return sum;
}

vec sumvec2(vec&v) {
	int sum = 0;
	for (auto it = v.begin(); it!=v.end(); it++) {
		sum += *it;
	}

	vec r = {sum};
	return r;
}

int main()
{
	vec v = {0,1,2,3,4,5,6,7,8,9};
	int result =sum_vec(v);
	std::cout<< result << std::endl;
	auto result2 = sumvec2(v);
	for (auto i : result2) std::cout << i <<std::endl;

	int rows;
	int columns;

	std::cout << "Enter number of rows : \n";
	std::cin >> rows;

	std::cout << "Enter number of columns : \n";
	std::cin >> columns;

	vecofvecs r (rows, std::vector<std::string>(columns,"*"));

	for (auto i =0; i < rows ; i++) {
		for (auto j =0; j < columns; j++) {
			std::cout << r[i][j];
		}
		std::cout << std::endl;
	}


std::cout<< " ************************************************ \n";
std::cout<< "              with iterators                      \n";
std::cout<< " ************************************************ \n";

	for(auto p = r.begin(); p != r.end(); p++) {
		for (auto q = p->begin(); q != p->end(); q++) {
			std::cout << *q <<std::endl;
		}
		std::cout << std::endl;
	}
	return 0;
}