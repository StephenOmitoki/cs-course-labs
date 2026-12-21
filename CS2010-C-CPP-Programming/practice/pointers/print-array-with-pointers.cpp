#include <iostream>
using namespace std;

int main()
{
	int a[10] = {1,2,3};
	int b[] = {1,2,3};

	int* ptr_a = a;
	int* ptr_b = b;
	int i;

	int size_a = sizeof a/ sizeof a[0];
	int size_b = sizeof b/ sizeof b[0];

	cout << "Print the arrays" ;

	//for loop to print out  array a
	for (int i = 0; i < 10; i++) {
		cout << *(ptr_a + i) << " ";

	}

	cout << endl;

	//for loop to print out array b

	for (int i = 0; i < 10; i++) {
		cout << *(ptr_b + i) << " ";

	}

	cout << endl;



	cout << "Print the arrays backwards";

	for ( int (size_a - 1); i >= 0; --i) {
		cout << *(ptr_a + i) << " ";
	}

	cout << endl;


	for (int (size_b - 1); i>=0; --i) {
		cout << *(ptr_b + i) << " ";
	}

	cout << endl;

	return 0;
}