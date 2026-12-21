#include <iostream>


int main()
{

	const int x = 23;
	int *y = (int *)&x;
	// x = 45;
	*y  = 45;

	std :: cout << &x << " " << y << "Hello World";
	return 0;
}