#include <vector>
#include <utility>


using int_vec = std::vector<int>;
using un_op = int (*)(int);
using bool_op = bool (*)(int);
using gen_op = int (*)(int);
using pair_int = std::pair<int,int>;
using pair_vec = std::vector<pair_int>;

int_vec map(int_vec &v, un_op op) {
	int_vec result;
	for(auto &e:v) result.push_back(op(e)); //apply op to each element in the vector

	return result;
}

int_vec filter (int_vec &v, bool_op op) {
	int_vec result;
	for(auto &e:v) if (op(e)) result.push_back(e); //filter element with op

	return result;
}

int_vec generate(int n, gen_op op) {
	int_vec result;
	for(int i =1; i < n+1; i++) result.push_back(op(i)); //apply op to the each element from 1 to n

	return result;
}



pair_vec zip(int_vec &a, int_vec &b) {
	pair_vec result;
	int n = a.size();
	for(int i =0; i < n; i++) result.push_back({a[i],b[i]});

	return result;
}












//helper functions
//------------------------------------------------------------------------
int square(int x) {
	return x*x;
}
int double_num(int x) {
	return 2 *x;
}

bool is_positive(int x) {
	return x > 0;
}
bool is_even(int x) {
	return x % 2 == 0;
}


int count(int i) {
	return i;
}

int squares(int i) {
	return i * i;
}

//-------------------------------------------------------------------------