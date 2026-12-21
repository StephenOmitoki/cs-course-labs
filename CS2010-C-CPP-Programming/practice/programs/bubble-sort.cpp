#include <iostream>
#include <vector>
using vec = std::vector<int>;

const int MIN = 2;
const int MAX = 20;


//function prototypes

int readN();
vec readArray(int N);
void bubbleSort(vec &A);
void printArray(const vec &A);

int readN() {
	int N;
	//Ask for N

	while(true) {
		std::cout << "Enter a value for N: ";
		std::cin >> N;

		if (N >= MIN  && N <= MAX) break;

		std::cout << "Sorry N must be >=" << MIN << " and <= " << MAX << ", Try again." << std::endl;

	}
	return N;
}

vec readArray(int N) {
	//Read N numbers

	vec A(N);
	std::cout << "\nEnter number\n";

	for (int i=0; i < N; i++) {
		std::cout << i +1 << " : ";
		std::cin >> A[i];
	}


	return A;
}


void bubbleSort(vec &A) { //Bubble sort

	int N = A.size();

	for(int i = N-1; i > 0; i--) {
		for(int j =0; j <i; j++) {
			if (A[j] > A[j+1]) {
				int tmp = A[j];
				A[j] = A[j+1];
				A[j+1] = tmp;


			}
		}
	}


}



void printArray(const vec &A) {
	std::cout << "the sorted array is : \n\n";

	for (auto e:A) std::cout<< e << " "<< "\n";

	std::cout << "done!";

}





int main()
{
	int N = readN();
	vec A = readArray(N);
	bubbleSort(A);
	printArray(A);








	return 0;
}