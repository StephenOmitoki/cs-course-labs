#include <iostream>
#include <cmath>


int gcd(int num1,int num2);

int main()
{
	int num1,num2;
	std::cout << "Enter two integers" << std::endl;
	std::cin >> num1 >>num2;

	int result = gcd(num1,num2);

	std::cout << "The gcd of " << num1 << " and " << num2 << " is " <<

	          result << std::endl;

	return 0;
}

int gcd(int num1,int num2) {


	int a = std::abs(num1);
	int b = std::abs(num2);
	int temp;
	while(b!=0) {
		temp =b;
		b = a%b;
		a=temp;

	}
	return a;
}