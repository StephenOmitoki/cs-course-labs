/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>

extern int x1;
extern char *x2[];
extern float x3;

extern float fn1(int a, int b);
extern void fn2(char a);

static int localvar, anothervar;

int main() {
	fn1(x1,x1);
	fn2(x2[0][0]);
	std::cout << x2[2] << std::endl;
	std::cout << x3 << std::endl;

	return 0;
}
