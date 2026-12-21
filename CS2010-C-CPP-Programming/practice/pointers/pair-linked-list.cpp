#include <iostream>  
#include <utility> // needed for pair
using namespace std;

using point_t = pair<int,int>;

struct poly_t {
    point_t p;
    poly_t *nextp;
};

poly_t *shape = nullptr;

poly_t *makePoint(int x, int y) {
    auto t = new poly_t;
    // poly_t tmp;
    // auto t = &tmp;
    t->p = make_pair(x,y);
    t->nextp = nullptr;
    return t;
}

int main()
{
    int x,y;
    while (cin >> x >> y) {
        auto t = makePoint(x,y);
        if (!shape)
            shape = t;
        else {
            t->nextp = shape;
            shape = t;
        }
    }
    auto tmp = shape;
    while (tmp) {
        std::cout << '(' << tmp->p.first << ',' << tmp->p.second << ") ";
        tmp = tmp->nextp;
    }


    return 0;
}