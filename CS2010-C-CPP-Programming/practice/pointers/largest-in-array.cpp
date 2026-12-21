#include <iostream>

const int MAX = 10;
int numbers[MAX] = {7, 6, 5, 23, 45, 4, 1,2, 3, 4};

int findMax(int *arr, int n) {
	int largest = *arr;
	arr++;
	for(int i =1; i < n; i++, arr++) {
		if(*arr > largest) largest = *arr;
	}
	return largest;
}

int main()
{
	std::cout<<"largest is " << findMax(numbers, MAX) << '\n';

	return 0;
}