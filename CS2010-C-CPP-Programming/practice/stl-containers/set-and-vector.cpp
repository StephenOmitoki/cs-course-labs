#include <iostream>
#include <vector>
#include <set>

using vec = std::vector <int>;
using set = std::set<int>;

void printsortedvec(const vec& v ) {

	set s(v.begin(), v.end());
	for (auto num: s) {
		std::cout << num << " ";
	}

	std::cout << std::endl;
}





void printVec(const vec& v) {


	for (auto i : v) {

		std::cout << i << " ";
	}
	std::cout << std::endl;
}



int main() {

	vec v = {13,4,5,6,1,2,3};
	printsortedvec (v);
	printVec(v); 






	return 0;
}













































// #include <iostream>
// #include <vector>
// #include <set>

// using vector = std::vector<int>;
// using multiset = std::multiset<int>;

// vector InitVec(multiset& ms, vector& v) {
// 	ms(v.begin(), v.end());
// 	v.clear;






// 	return v;
// }

// int main() {








// 	return 0;
// }






































// #include <iostream>
// #include <string>

// class Employee {

// private:
// 	std::string name = "Mark";
// 	char initial = 'M';
// public :
// 	void print() const {

// 		std::cout << "Employee name is "<< name << "  . And his initial is : " << initial;
// 	}

// };

// int main() {




// 	Employee e;
// 	e.print();





// 	return 0;
// }