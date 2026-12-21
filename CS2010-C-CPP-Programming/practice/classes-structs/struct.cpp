#include <iostream>
//
// old -school c structure definition
//
struct point_t {
    int x;
    int y;
};
// or
typedef struct  {
    int a[20];
    int n;
} poly_t;



int main()
{
    struct point_t p,q;
    poly_t pgon{{1,2,3,4},4}; //initializer list inits fields of struct, will explain this
    for (int i=0; i <pgon.n;i++)
        std::cout << pgon.a[i] << " ";
    std::cout <<'\n';
//
// notice that since this is c++ we don't need the struct keyword, see below
//
    point_t pt1{1,2};   //initializer list inits fields of struct
    std::cout<<pt1.x << " " << pt1.y <<'\n';
    point_t pt2;
    pt2 =pt1;   //shallow copy!!!!!!!!!!!
    std::cout<<pt2.x << " " << pt2.y <<'\n';  
//
// in C++ the  struct definition automatically does the using
// and associates the alias rect_t with the structure definition
//
    struct rect_t {
        point_t p1,p2;
    };
    rect_t r{{9,8},{7,6}};
    std::cout << r.p1.x << r.p1.y << r.p2.x << r.p2.y << '\n';
    r.p1 = pt1;   //shallow copy
    std::cout << r.p1.x << r.p1.y << r.p2.x << r.p2.y << '\n';   
    return 0;
}