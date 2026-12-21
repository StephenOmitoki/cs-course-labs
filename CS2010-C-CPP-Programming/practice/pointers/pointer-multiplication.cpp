#include <iostream>

int mul(int*x);
int main()
{
	int a;
	int y = mul(&a);

	std::cout << "Square: " <<y << std::endl;
	std::cout << "Value of a: " << a << std::endl;

	return 0;
}

int mul(int*x) {
	*x =9;
	int y= (*x) * (*x);

	return y;
}