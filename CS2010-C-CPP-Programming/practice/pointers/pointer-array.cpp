#include <iostream>

int print(int *a) {
	std::cout << "in function " << sizeof a/sizeof a[0];
	return 0;
}

int print1(int*a, int n) {
	for (int i = 0; i < n; i++)
		std::cout << a[i] << " ";

	return 0;
}

int *f(int *n) {
	*n = (*n) * (*n);
	return n;
}

int max (int a=3, int b =3) {
	return a +b;
}

char max (char a, char b) {
	return a;
}

int main()
{
	int a[5] = {1,2,3,4,5};
	std::cout << sizeof a /sizeof a[0];
	std::cout << std::endl;
	print(a);
	std::cout << std::endl;
	print1(a, 5);
	std::cout << std::endl;

	int y = 3;
	int *x = f(&y);
	std::cout << *x;
	std::cout << std::endl;

	std::cout  << max()  << " " << max(23) << " " << max (23,34) << " " << max('a', 'b');
	return 0;
}