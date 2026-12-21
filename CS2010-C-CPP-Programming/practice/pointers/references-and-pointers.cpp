#include <iostream>


int main()
{
// 	int val = 23;
// 	int &intval = val;
// 	int &intval2 = val;
// 	std:: cout << intval << " " << val<<'\n';
// 	intval = 34;

// 	std::cout<< intval << " " << val<<'\n';
// 	int val2 = 23;
// 	intval = val2;
// 	std:: cout << intval << " " << val<<'\n';

	int  y = 23;
	int &x = y;
	int *z; // creating a pointer to the variable y

	z = &y;
	// z = y;
	*z = 0; //dereference the pointer and change the literals with assignment operation
// 	z= nullptr;
// 	z = NULL;

	z = &y;



	std:: cout << y << " " << x <<" " << *z << " " << z << std::endl;

	return 0;
}