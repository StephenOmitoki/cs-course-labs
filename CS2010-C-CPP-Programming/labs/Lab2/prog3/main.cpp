/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>



int main() {

// 	typedef int* VEC;
// 	typedef VEC* MATRIX;


// 	int a = 5;
// 	int* ptr_a = &a;
// 	VEC v = &a;
// 	VEC* ptr_v = &v ;
// 	MATRIX m = &v;

// 	std::cout << "Value of a using v: " << *v << std::endl;
// 	std::cout << "Value of a using m: " << **m << std::endl;
	
	
	
	
	
	
	
	
	
	
	using vec = int*;
	using matrix = vec*;
	
	int a = 5;
	//int* ptr_a = &a;
	
	vec v = &a;
//	vec* ptr_v = &v;
	matrix m= &v;
	
	std::cout << "Value of a using v: " << *v <<std::endl;
	std::cout << "Value of a using m: " << **m <<std::endl;
	
	
	

	return 0;
}
