#include <iostream>
#include <vector>
#include <string>
using namespace std;







typedef vector<string> dict_t;
dict_t dictionary= {"my","name","is","nobody"};
int main(void) {
	char alfa[]= {"defghijklmnopqrstuvwxyzabc"};
	for( auto &i : dictionary )
		for (auto &j : i) j = alfa[j - 'a'];
	for (auto i : dictionary)
		cout << i << endl;
	return 0;
}












































// int mystery (int,int);
// int main () {
// 	int x,y;
// 	cout << "Enter two integers : " ;
// 	cin >> x >> y;
// 	cout << "the result is "  << mystery(x,y)<< endl;
// 	return 0;
// }
// int mystery(int a, int b)
// /*
//  b must be positive
// */
// {
// 	if ( 1 == b) return a;
// 	else return a + mystery(a,b-1);
// }

// int mystery2( const char *);
// int main() {
// 	char string[80];
// 	cout << "Enter a string: ";
// 	cin >> string;
// 	cout << mystery2(string);
// 	return 0;
// }
// int mystery2( const char *s) {
// 	int x = 0;
// 	for (; *s != '\0'; s++) ++x;
// 	return x;



//}