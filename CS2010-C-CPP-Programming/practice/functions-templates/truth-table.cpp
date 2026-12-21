#include <iostream>

int F(int A, int B, int C) {
	return   !A && B || !C;
}

int main()
{
	for (auto A =0; A <=1; A++)
		for(auto B=0; B<=1; B++)
			for(auto C= 0; C <=1; C++)
				std::cout << A << " " << B << " " << C << " " << F(A,B,C) << std::endl;
	return 0;
}