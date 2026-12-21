#include <iostream>

using namespace std;

class point {
public:
	int x = 0, y = 0;
public:
	// Constructor definitions
	point() = default;  // Default constructor
	point(int u, int v) {  // Parameterized constructor
		x =u;
		y=v;
	}
	point(istream &i) {
		i >> x >> y;  // Reading x and y from input stream
	}

	// Member functions
	const	int maxCoor()  {
		return (x > y) ? x : y;  // Returns the larger of x and y
	}

	const int xCoor()  {
		return x;  // Returns the x coordinate
	}

	int yCoor() const {
		return y;  // Returns the y coordinate
	}

	point& addP(const point &p) {
		x += p.x;  // Adds p's x coordinate to the current x
		y += p.y;  // Adds p's y coordinate to the current y
		return *this;  // Returns the updated point
	}
};

// Non-member functions

point add(const point &p1, const point &p2) {
	return point(p1.x + p2.x, p1.y + p2.y);  // Returns a new point with the sum of coordinates
}

ostream &print(ostream &out, const point &p) {
	out << "(" << p.x << ", " << p.y << ")";  // Prints the point in the format (x, y)
	return out;
}

istream &read(istream &in, point &p) {
	in >> p.x >> p.y;  // Reads x and y from the input stream
	return in;
}

int main() {
	point p1(3, 4);  // Create a point with coordinates (3, 4)
	point p2(5, 6);  // Create a point with coordinates (5, 6)
	//point p4(48);
//print(cout, p4) << endl;
	cout << "Point 1: ";
	print(cout, p1) << endl;  // Prints point p1

	cout << "Point 2: ";
	print(cout, p2) << endl;  // Prints point p2

	cout << "Max coordinate of p1: " << p1.maxCoor() << endl;  // Prints the max coordinate of p1

	point p3 = add(p1, p2);  // Adds p1 and p2 to create a new point p3
	cout << "Sum of points p1 and p2: ";
	print(cout, p3) << endl;  // Prints the sum of p1 and p2

	cout << "Enter new coordinates for point p3: ";
	read(cin, p3);  // Reads new coordinates for p3
	cout << "Updated p3: ";
	print(cout, p3) << endl;  // Prints updated p3

	return 0;
}
//classes