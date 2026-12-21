#include <iostream>
#include <vector>
#include <utility>

using vec= std::vector<int>;
using matrix = std::vector<vec>;
using pairs = std::pair<int, int>;
using vec_pair = std::vector<std::pair<int,int>>;

using un_op = int (*)(int);

matrix generate(int N, un_op op) {
	matrix result;
	//vec elem;

	for(int i =0; i < N; ++i) {
		//elem.push_back(op(i));
		vec row;
		for(int j =0; j <N; ++j) {
			row.push_back(op(i+j));
		}
		result.push_back(row);
	}


	return result;
}




matrix zip(matrix &v, matrix &w) {
	matrix result;
	for(auto i=0; i < v.size(); i++) {
		vec elem;
		for(auto j =0; j < w[i].size(); j++) {
			elem.push_back(v[i][j]);
			elem.push_back(w[i][j]);
		}
		result.push_back(elem);
	}





	return result;
}


vec_pair zip_pair(matrix &v, matrix &w) {
	vec_pair result;
	for(auto i=0; i < v.size(); i++) {
		//	std::vector<std::pair<int,int>> row;
		for(auto j =0; j < w[i].size(); j++) {
			result.push_back(std::make_pair(v[i][j], w[i][j]));

		}
		//	result.push_back((row));
	}





	return result;
}







int square(int x) {
	return x*x;
}

int main()
{	int N = 8;

	matrix r = generate(N, square);

	for (auto &e: r)
		for(auto &i : e)
			std::cout << i << " ";
	std::cout << '\n';




	matrix	v = matrix(4,(vec(4,0)));
	matrix	w = matrix(4,(vec(4,1)));

	matrix z = zip(v,w);
	std::cout << std::string(80, '*') << '\n';
	for(auto &e:z)
		for (auto &i:e) std::cout << i << " ";
	std::cout << std::endl;


	vec_pair a = zip_pair(w,z);
	std::cout << std::string(80, '*') << '\n';
// 	for(auto &e:a) {
// 		for (auto &i:e) {
// 			std::cout << i.first << ", " << i.second;
// 		}
// 		std::cout << std::endl;


	for (auto &e:a) {
		std::cout << e.first << " , " << e.second;
	}
	std::cout << std::endl;
	return 0;
}