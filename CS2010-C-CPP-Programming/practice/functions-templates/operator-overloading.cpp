#include <iostream>
#include <vector>

using namespace std;

using VEC = vector<int>;
using MAT = vector<VEC>;

ostream & operator<< (ostream &o, VEC &v) {
    o << "[ ";
    for (auto e : v)
        o << e << ' ';
    o << "] ";
   return o;
}

ostream & operator<<( ostream &o, MAT &m) {
    o <<"\n (\n";
    for(auto e :m )
       o << e << '\n';
    o <<"  )\n";
    return o;
}

VEC operator+(VEC &a, VEC &b) {
    if ( a.size() != b.size())
        throw std::invalid_argument("Vectors must have the same size.");
    VEC t;
    t.resize(a.size());
    for ( auto i =0; i < a.size(); i++)
        t[i] = a[i]  +b[i];
    return t;
}

VEC &operator+=(VEC &v,int c) {
    for (auto &e : v)
         e += c;
    return v;
}
int main()
{
    VEC s{1,2,3,4,5,6,7,8};
    VEC t{8,7,6,5,4,3,2,1};
    MAT m{ {1,2,3},{2,3,4}};
    std::cout<<s << " " << t << std::endl;
    try {

        VEC r = s + t;
        std::cout << r ;
        std::cout << m;
        std::cout << (r +=2);
        std::cout << r;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}