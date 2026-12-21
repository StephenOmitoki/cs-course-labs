/*
  robot can take one step right or one step down . no reversing
*/
#include <iostream>
#include <vector>
#include <algorithm>

using std::vector;

using VEC = vector<int>;
using MATRIX = vector<VEC>;

int robotCollect(MATRIX &C)
{

	int n = C.size();
	int m = C[0].size();

	VEC v(m,0);
	MATRIX F(n,v);

	F[0][0] = C[0][0];
	for (int i=1; i <m; i++)
		F[0][i] = F[0][i-1] + C[0][i];
	for (int i=1; i < n; i++) {
		F[i][0] = F[i-1][0] + C[i][0];
		for (int j = 1; j< m; j++)
			F[i][j] = std::max(F[i-1][j],F[i][j-1]) + C[i][j];
	}

	for (auto v : F) {
		for (auto elem : v)
			std::cout << elem << " ";
		std::cout << '\n';
	}
	
	return F[n-1][m-1];
}
int main() {

	MATRIX C = {
		{0,0,0,0,1,0},
		{0,1,0,1,0,0},
		{0,0,0,1,0,1},
		{0,0,1,0,0,1},
		{1,0,0,0,1,0}
	};

	std::cout<<robotCollect(C);



	return 0;
}