#include <iostream>

void add (int &x, int y) {
	x = x +y;
	return;
}

int main()
{
	int a []= {1,2,3,4,5};
	int sum = 0;
	for(int i =0; i < 5; i++)
		add(sum, v[i]);

	std::cout << sum;
	return 0;
}