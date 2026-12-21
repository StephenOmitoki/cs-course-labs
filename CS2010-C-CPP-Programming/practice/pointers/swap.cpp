#include <iostream>



int main()
{	int a[]= {8,9};
	int temp;
	temp= a[0];
	a[0] = a[1];
	a[1]= temp;



	for (int i =0; i < 2; i++) {




		std::cout << a[i];
	}
	return 0;
}