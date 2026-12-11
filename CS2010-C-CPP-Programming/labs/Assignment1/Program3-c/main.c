/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>

void swap (int* const x, int * const y) {
	int tmp;
	tmp = *x;
	*x=*y;
	*y = tmp;
}

int main(void)
{
	int a =5, b=7;
	swap(&a, &b);
	printf("%d%d\n",a, b);


	return 0;
}
