#include <iostream>
#include <vector>
#include <utility>
#include "functions.h"


int main()
{
	int_vec v = {1,2,3,4,-4,-3,-2,-1,0};
	int_vec x = {5,6,7};
	int_vec y = {8,9,10};


	auto r1 = map(v, square);
	auto r2 = map(v, double_num);
	auto r3 = filter(v, is_positive);
	auto r4 = filter(v, is_even);
	auto r5 = generate(7, count);
	auto r6 = generate(8, squares);

	auto z = zip(x,y);


	std::cout<< std::string(20, '*') << "map r1"<< std::string(20, '*') << '\n';
	for(auto e: r1) std::cout << e << " " <<'\n';

	std::cout<< std::string(20, '*') << "map r2"<< std::string(20, '*') << '\n';
	for(auto e: r2) std::cout << e << " " << std::endl;

	std::cout<< std::string(20, '*')<< "filter r3"<< std::string(20, '*') << '\n';
	for(auto e: r3) std::cout << e << " " <<'\n';

	std::cout<< std::string(20, '*')<<"filter r4"<< std::string(20, '*') << '\n';
	for(auto e : r4) std::cout << e << " " << std::endl;

	std::cout<< std::string(20, '*')<<"generate r5"<< std::string(20, '*') << '\n';
	for(auto e : r5)std::cout << e << '\n';

	std::cout<< std::string(20, '*')<<"generate r6"<< std::string(20, '*') << '\n';
	for(auto e : r6) std::cout << e << '\n';

	std::cout<< std::string(20, '*')<< "zip"<< std::string(20, '*') << '\n';

	for(auto e :z)std::cout << e.first << " " << e.second << std::endl;


	return 0;
}