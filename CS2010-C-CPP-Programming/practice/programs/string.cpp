#include <iostream>
#include <string>
#include <cctype>

using std::string;
int main()
{
// 	int n =10;
// 	string a (n, 'c');
// 	for (int i=0; i <5; i++)
// 	std::cout << string(i, '*') << std::endl;

// 	int n =10;
// 	string a (n, 'c');
// 	for (int i=0; i <5; i++)
// 	std::cout << string(4-i, ' ') << string (i,'*') << std::endl;


	string s= "abc";
	string p = "def";

	p += s;

// 	for (auto i =0; i <2; i++){
// 	    p[i]=toupper(p[i]);
// 	    std::cout << p[i] << '\n';

// 	}


	for (auto &ch : p) {
		ch= toupper(ch);
		std::cout << ch << '\n';
	}
	std::cout << p << '\n';

	//std::cout << (s + p);
// 	string done ="done";
// 	std::cin >> s;
// 	while(1) {
// 		getline(std::cin, s);
// 		std::cout << "<" << s << ">" << '\n';
// 		if (s == done) break;
// 	}




	return 0;
}