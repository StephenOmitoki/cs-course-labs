#include <iostream>
#include <vector>
#include <string>

using vec = std::vector<int>;

struct Data {
	vec vector;
	int element;



	void addElement(int element) {
		vector.push_back(element);
	}

	void printVec() {
		for (auto i = 0; i < vector.size(); i++) {
			std::cout << vector[i] << std::endl;
		}
	}

};

int main() {
	Data d;

	d.addElement(6);
	d.addElement(5);
	d.addElement(7);


	d.printVec();




	return 0;
}

