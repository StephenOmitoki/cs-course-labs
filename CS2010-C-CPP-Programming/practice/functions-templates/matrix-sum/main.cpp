#include <iostream>
#include "funcs.h"
#include <vector>

using row = vector<int>;

int main()
{	row a= {1,2,3,4,5,6,7,8,9};
	auto r = sum(a);
	for(auto e:r) std::cout << e << " ";

	return 0;
}