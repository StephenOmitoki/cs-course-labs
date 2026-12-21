#include <iostream>
#include <vector>
using vec= std::vector<int>;

struct POINT;

using MEMORY = POINT[10];
using POINT_PTR = int;

struct POINT {
	int x;
	int y;
//	POINT *p;

POINT_PTR p;


//int p;
};

// struct POLY {
// 	POINT vec1[20];
// 	std::vector <POINT> vec;

// };

/*	POINT initPoint(int x =0; int y =0){
	    POINT tmp;
	    tmp.x =x;
	    tmp.y =y;
	    return tmp;
	}

*/

bool colinear(POINT p){
    return true;
}


struct fc {
    
    short int a;
    short int b;
    
}
int main()
{
    
    
    POINT p = initPoint(5);
    POINT q = initPoint(12,13);
    POINT *r = initPoint();
    MEMORY m;
    POINT_PTR nextP =0;
    
	POINT_PTR p = nextP++;
	POINT_PTR q = nextP++;
	//POINT q;
	
	m[p].x =5;
	m[p].y =7;
	
	m[p].p = q;
	
	m[q].x = 12;
	m[q].y = 13;
	m[q].p = 0;
	

std::cout << m[p].x << " " << m[p].y << std::endl;
std::cout << m[q].x << " " << m[q].y << std::endl;

std::cout << p.x << " " << p.y << colinear(p,q,*r) << std::endl; 

fc a;
std::cout << sizeof(a);

// 	std::cout << p.x << " " << p.y << '\n';
// 	std::cout << q.x << " " << q.y << '\n';
// 	std::cout << (*(p.p)).x << " "<< (*(p.p)).y << '\n';
// 	std::cout << (p.p) -> x << " " << (p.p)->y << '\n';















// 	POINT p {2,3};

// 	P

// 	std::cout << p.x << " " << p.y << std::endl;
// 	std::cout << std::string(80, '*') <<std::endl;

// 	POLY shape;
// 	shape.vec.push_back(p);

// 	shape.vec.push_back(POINT{1,2});


// 	for(auto &e:shape.vec) std::cout << e.x << " " << e.y << '\n';

	return 0;
}