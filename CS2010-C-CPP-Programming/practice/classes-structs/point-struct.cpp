#include <iostream>

struct Point {
	int x;
	float y;

	Point(): x(0),y(0.0) {} //Default constructor
	Point(int xval, float yval): x(xval), y(yval) {} //Overloaded constructor
	Point (std:: istream& is ) {
		std:: cout << "Enter the value for x: ";
		is >> x;
		std:: cout << "Enter the value for y: ";
		is >> y;
	}

	void display() const {
		std:: cout << "x: " << x << " " << "y: " << y << std:: endl;
	}

};
int main () {
	Point p1;
	std:: cout << "Default constructor" << " ";
	p1.display();

	Point p2(std:: cin);
	std::cout << "User input constructor " << " ";
	p2.display();

	Point p3 (3, 7.2);
	std::cout << "Overloaded constructor "<< " ";
	p3.display();




	return 0;
}
