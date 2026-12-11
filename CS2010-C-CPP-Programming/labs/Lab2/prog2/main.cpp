/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>


int main()
{
	double x,y;

	std::cout << "Enter value for x : " << std::endl;
	std::cin >> x ;

	std::cout << "Enter value for y: " << std::endl;
	std::cin >> y;


	double* ptr_x = &x;
	double* ptr_y = &y;

	double sum = *ptr_x + *ptr_y;

	std::cout << "x = " << x << std::endl;
	std::cout << "y = " << y << std::endl;

	std::cout << "Sum of x and y = " << sum << std::endl;





	return 0;
}