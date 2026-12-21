#include <iostream>

using FUNC_PTR = bool (*)(int,int);

void bubble_sort(FUNC_PTR f, int *A, int N) {
	for ( int i = N-1;  i>0; i--)
		for ( int j = 0; j < i; j++)
			if (f(A[j], A[j+1])) {
				int tmp = A[j];
				A[j] = A[j+1];
				A[j+1] = tmp;
			}
}

bool large(int a, int b) {
    return a< b;
}

bool small(int a, int b) {
    return a> b;
}
int main()
{

	int A[20] = {7,-1,4,-3,5,6};
	int N = 6;
	
	bubble_sort(large,A,N);
	for ( auto e : A)
		std::cout << e << ' ';
	std::cout << std::endl;
	
	bubble_sort(small,A,N);
	for ( auto e : A)
		std::cout << e << ' ';
	return 0;
}