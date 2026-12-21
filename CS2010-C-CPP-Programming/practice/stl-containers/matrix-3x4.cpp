#include <iostream>
#include <vector>
using namespace std;



int main()
{
	using VEC = vector <int>;
	using MATRIX = vector <VEC>;
	
    int i;
    
	//declare and print a 3x4 MATRIX

	MATRIX m(3,VEC(4,0));

	for (auto i = 0; i < 3; i++) {
		for (auto j = 0 ; j < 4; j++)
		 
		
		cout << m[i][j] << " " ;
		}
    cout << endl;
	

	return 0;
}