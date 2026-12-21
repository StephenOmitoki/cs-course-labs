#include <iostream>
#include <vector>
using namespace std;

using row= vector<int>;
using matrix = vector<row>;


row sum( row& a) {
	row result;
	for(auto &i : a) {
		i +=2;
		result.push_back(i);


	}

	return result;
}

