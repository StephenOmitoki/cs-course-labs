#include <iostream>

struct point {
	int x;
	int y;

	point *next;
};

int main()
{
	point *p = new point (2,3, nullptr);
	point *q = new point(4,5,nullptr);
	
	std::cout << p ->x << p->y;
	
	p ->next = q;
	q ->next = p;
	
	point *tmp = p;
	while(tmp != nullptr){
	    std::cout << tmp -> x << tmp->y;
	    tmp = tmp -> next;
	}

	delete p;
	delete q;

	return 0;
}