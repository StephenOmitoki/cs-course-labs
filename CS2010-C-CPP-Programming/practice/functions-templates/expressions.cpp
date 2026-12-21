#include <iostream>



int main()
{

	unsigned x = 14;
	for(int i = 0; i < 10 ; i++)

		std::	cout << i << (( i < 9)? ",": " ");
	std::cout << std::endl;
	std::cout << (x >> 1);
	return 0;
}