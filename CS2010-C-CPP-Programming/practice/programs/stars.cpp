#include <iostream>
using namespace std;
int main()
{




//	The following code should print the values 1 to 10.
// int n = 1;
// while ( n <= 10 ) 
//  std::cout << ++n << std::endl;
 
//  for (int n=1; n <=10; n+=1)
//  std::cout << n << std::endl;























//   for (int row = 1; row <= 8; row++) {          // 8 rows
//         for (int col = 1; col <= 8; col++) {      // 8 columns
//             // Checkerboard pattern logic
//             if ((row + col) % 2 == 0)
//                 std::cout << "* ";  // star on even sum of row+col
//             else
//                 std::cout << ' ';   // space on odd sum of row+col
//         }
//         std::cout << std::endl;          // move to next row
//     }









//  const int n = 10; // number of lines

//      cout << "Pattern (d):" << endl;
//     for (int i = 1; i <= n; i++) {
//         for (int j = 1; j < i; j++) // leading spaces
//             cout << ' ';
//         for (int j = 1; j <= n - i + 1; j++)
//             cout << '*';
//         cout << endl;
//     }












	int size;
	std::cout << "Enter size: ";
	std::cin >> size;

	for(int i = 0; i<size; i++) {
		for(int j=0; j<size; j++) {
			if (i==0 || i == size-1 || j==0 || j==size-1) {
				std::cout << "*";
			}
			else
				std::cout << " ";
		}
		std::cout << "\n";

	}

	return 0;
}