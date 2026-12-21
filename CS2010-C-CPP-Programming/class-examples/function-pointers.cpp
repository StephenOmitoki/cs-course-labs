#include <iostream>
#include <vector>

using std::vector;

vector<int> v = {1,2,3,4,5,6};

int A[] = {1,2,3,4,5};

using FUNC_PTR = int(*)(int,int);

int min(int a, int b) {
	return (a>b? b:a);
}
int max(int a, int b) {
	return (a>b? a:b);
}

int add(int a,int b) {
	return a + b;
}

int mult(int a,int b) {
	return a*b;
}

int op(FUNC_PTR f, int x, int y) {
	return f(x,y);
}



int main()
{

	FUNC_PTR f = add;
//    int (*f)(int,int) = add;

	int cnt = 0;
	for (auto e : A)
		cnt++;

	int *tmp =A;
	int sum = 1;
	for (int *tmp = A; (tmp-A) != cnt; tmp++ ) {
		std::cout << *tmp;
		sum = op(min,sum,*tmp);
	}
	std::cout << "****" << sum <<'\n';
//-----------------------------------------------------------------------------------------



	int acc =1;
	for (auto &e: v) {
		acc =op(min, acc, e);

	}
	std::cout << "min of vector: " << sum <<"\n";

	int acc1=1;
	for(auto &e: v) {
		acc1= op(max, acc1, e);
	}


	std::cout << "max of vector: " << acc1 <<"\n";

	int acc2 =1;
	for(auto &e: v) {
		acc2 = op(add, acc2, e);
	}
	std::cout << "addition of the elements in the vector: " << acc2 <<"\n";

	int acc3=1;
	for(auto &e: v) {
		acc3 = op(mult, acc3, e);
	}
	std::cout << "multiplication of the elements in the vector: " << acc3 << "\n";

	return 0;
}