#include <iostream>
#include <vector>
#include <utility>
#include <string>


using int_vec = std::vector<int>;
//using vec_vec = std::vector<std::vector<int>>;
//using int_set = set<int>;
//using int_multiset = multiset<int>;
//using map = map<string, int>;
//using multimap = multimap<int, string>;
//using int_pair = std::pair<int, int>;
//using vec_pair = std::vector<std::pair<int, int>>;
//using int_tuple = tuple<int, int, int>;
//using priority_queue = priority_queue<int>;

struct PRACTICE {
	int x,y,z,sum;
	int_vec vector;
	//vec_vec vvec;
	//int_set set;
	//int_multiset multiset;
	//map rating;
	//multimap listrating;
	//int_pair pair;
	//vec_pair vpair;
	//int_tuple tuple;
	//priority_queue highest;




	int_vec addVec(int_vec &v, int &x, int&y) {

		int sum = x + y;


		size_t initial_size = v.size();
		for (auto i = 0; i < initial_size; i++ ) {
			v.push_back(sum);
		}

		return v;

	}

	void printVec(const int_vec &v) {
		for (const auto& i :v) {
			std::cout << i << std:: endl;
		}
	}
};
int main () {

	PRACTICE practice;


	std::cout << "Enter the value of x: " << std::endl;
	std::cin >>practice.x ;

	std::cout << "Enter the value of y: " << std::endl;
	std::cin >> practice.y ;


	practice.z = 0;
	practice.sum = 0;
	practice.vector = {1,2,3};




	std::cout << "Initial vector in struct: " << std::endl;
	practice.printVec(practice.vector);

	practice.addVec(practice.vector, practice.x, practice.y);



	std::cout << "New Vector: " << std::endl;
	practice.printVec(practice.vector);




	return 0;
}
;