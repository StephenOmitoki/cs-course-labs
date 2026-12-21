#include <iostream>

int main()
{

	int a[10];
	for (int i=0; i <10; i++)
		a[i] = i;

	int n = 3;
	int *p = a+n;
	std::cout << *p << " ";
	for (int i = 1; i <= n; i++)
		std::cout << *(p+i) << " " << *(p-i) << " ";
	std::cout << '\n';

	return 0;
}