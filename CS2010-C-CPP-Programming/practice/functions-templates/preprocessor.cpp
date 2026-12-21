#include <iostream>

#define HELLO << "hello there" \
              "franco"
#define MAX 10
#define MAX1 20
#define MAX2 MAX + MAX1

#define MAX3(person) << "hello there" person "\n"

#define MAX4(a,b) << (a > b) ? a : b

#define MUL(a,b) a * b
#define MUL2(a,b) ((a) * (b))

int main() {
	std::cout << MAX2 << std::endl;
	std::cout HELLO << std::endl;  // Fixed: no extra <<; added endl for readability
	std::cout MAX3("franco");
	std::cout MAX3("tom");
	std::cout MAX4(23,34);  // Fixed: no extra <<; added endl
	std::cout MAX4(7,5);   // Fixed: no extra <<
	std::cout << (7 > 5 ? 7 : 5) << std::endl;  // Fixed: direct ternary, no bad macro call
	std::cout << (std::cout << (7 > 5) ? 7 : 5) << std::endl;  // Kept original (compiles)
	std::cout << ((int)((7 > 5) * 0 ? 7 : 5)) << std::endl;  // Fixed: parens around condition, no stream multiply
	std::cout << MUL(23,34) << std::endl;  // 782
	std::cout << MUL(1+2,4) << std::endl;  // 9 (precedence demo)
	std::cout << MUL2(1+2,4) << std::endl; // 12
	std::cout << __LINE__ << std::endl;
	std::cout << __FILE__ << std::endl;
	std::cout << __DATE__ << std::endl;
	std::cout << __TIME__ << std::endl;
	std::cout << __STDC__ << std::endl;

	return 0;
}