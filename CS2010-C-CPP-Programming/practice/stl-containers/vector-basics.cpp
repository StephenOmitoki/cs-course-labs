#include <iostream>
#include <vector>
using vec= std::vector<int>;

vec v = {1,2,3,4};
int A[5] = {0,1,2,3,4};

int add(int x, int y){
    return x+y;
}
int main()
{

	int count =0;
	for (auto e:A) count++;
	int *tmp = A;
	for(int i =0; i < count; i++) {
		std::cout << *tmp;
		tmp++;
	}
	std::cout << " ***** "<< count;
	return 0;
}