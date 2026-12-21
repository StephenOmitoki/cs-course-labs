#include <iostream>
#include <vector>
#include <string>

using vec = std::vector<int>;
using vec_string = std::vector<std::string>;

vec a = {1,2,3};
vec b = {-1,-2,-3};

vec_string p = {a,b};
vec_string q = {d,e};

template <typename T>
T mymax(T a, T b) {
	return (a>b)? a:b;
}
template < typename T>
void myswap (T &a, T &b) {
	T tmp = a;
	a = b;
	b = tmp;
}

int main()
{
	myswap(a, b);
	for(auto e : a)
		std::cout<< e << ' ';
	std::cout << "\n";
	for(auto e : b)
		std::cout << e << ' ';

	int x =5;
	int y = 6;

	auto f= myswap<int>;

	myswap(x, y);

	std::cout << x << ' ' << y << '\n';

	for(auto e: mymax(a,b)) std::cout << e <<  ' ';
	std::cout << '\n';

	myswap(p,q);
	for(auto e: p) std::cout << e << ' ';
	std::cout << '\n';

	for(auto e: q) std::cout << e << ' ';
	std::cout << '\n';


	return 0;
}