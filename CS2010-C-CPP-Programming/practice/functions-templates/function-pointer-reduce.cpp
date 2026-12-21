#include <iostream>
#include <vector>

using namespace std;

using int_vec = std::vector<int>;
using bin_op = int (*)(int, int);
using un_op = int(*)(int);
using bool_op = bool(*)(int);

int reduce(int_vec &v, bin_op op);
int_vec test_all(int_vec &v, bool_op op);

int add(int x, int y) {

	return x +y;
}

int mult(int x, int y) {
	return x *y;
}

bool neg(int x) {
	return x < 0;
}
int main()
{
	int_vec v = {1,2,3,-1,-2,3};

	cout << reduce(v,add) << '\n';
	cout << reduce(v,mult) << '\n';

	auto r= test_all(v, neg);
	for(auto e: v) cout << e << " ";

	return 0;
}

int reduce(int_vec &v, bin_op op) {
	int result = v[0];


	for(auto i = 1; i < v.size(); i++)
		result = op(result, v[i]);

	return result;
}

int_vec test_all(int_vec &v, bool_op op) {
	int_vec result;
	for(auto &e:v) result.push_back(op(e)? 1 : 0);

	return result;
}