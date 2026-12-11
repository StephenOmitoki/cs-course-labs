/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>

int main()
{
	int a =3, b =7, i;
	for(i =0; a!=b; i++) a++;
	if (a== b) {
		a++;
		b--;
		printf("in if <%d,%d>\n",a,b);

	} else printf("in else <%2d, %2d>\n",a,b);

	return 0;
}
