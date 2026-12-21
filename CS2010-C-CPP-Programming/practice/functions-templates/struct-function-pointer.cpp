#include <iostream>
using namespace std;

struct point;

using op_t = void (*) (point *, point&);
using print_t = void (*) (point *);

struct point {
    int x;
    int y;
    op_t f;
    print_t p;
};

void add(point *thisO, point &q) {
    thisO->x += q.x;
    thisO->y += q.y;
}

void print(point *thisO) {
    cout << '(' << thisO->x << ',' << thisO->y << ")\n";
}

int main()
{
    point p{1,2,add,print};
    point q{2,3,add,print};
    auto thisO = &p;
    p.f(thisO,q);
    p.p(thisO);
    std::cout<<"Hello World";

    return 0;
}