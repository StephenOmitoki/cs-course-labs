#include <iostream>
#include <vector>

template <class T>
using ELEM = std::vector<T>;

template <class T>
using VEC = std::vector<ELEM<T>>;

template <class T>
using action_t = T (*) (int);

template <class T>
using pred_t = bool (*) (T);

template <class T>
using map_t = T (*) (T,T);

int f(int i) {
    return i*i;
}

bool g(int i) {
    return i  > 0;
}

int h(int i) {
    return i  > 0;
}

template<class T>
T k( T i, T j) {
    return i + j;
}

#if 0
int k( int i, int j) {
    return i + j;
}
std::string k( std::string i, std::string j) {
    return i + j;
}
#endif

template <class T>
void printElem(ELEM<T> &v) {
    if (v.size() > 1 ) std::cout << "(";
    for (auto e : v)
        std::cout << e << " ";
    if (v.size() > 1 )  std::cout << ")" ;
    
}

template <class T>
void initVec(VEC<T> &v, ELEM<T> &&cons) {
    for (auto i: cons)
        v.push_back(ELEM<T>({i}));
}

template <class T>
void printVec(VEC<T> &v) {
    std::cout << "[";
    for (auto e =0; e <  v.size(); e++) {
        printElem(v[e]);
        std::cout << ((e == v.size()-1) ? " ": ", ");
    }
    std::cout << "]\n";
}

template <class T>
VEC<T> generate(int N, action_t<T> f) {
    VEC<T> tmp;
    for (int i=0; i< N; i++) {
        tmp.push_back(ELEM<T>({f(i)}));
    }
    return tmp;
}
template<class T>
VEC<T> zip(VEC<T> &v,VEC<T> &w ) {
    VEC<T> z;
    for (int i =0; i< v.size();i++) {
        ELEM<T> tmp(v[i].begin(),v[i].end());
        tmp.reserve(v[i].size() + w[i].size());
        tmp.insert(tmp.end(),w[i].begin(),w[i].end());        
        z.push_back(tmp);
    }
    return z;
}

template<class T>
VEC<T> filter(VEC<T> &v, pred_t<T> f)  {
    VEC<T> tmp;
    for (auto e : v) {
        bool yes = true;
        for (auto i :e ) 
            yes = yes  && (f(i)) ;
        if (yes) tmp.push_back(e);
    }
    return tmp;
}

template<class T>
VEC<T> map(VEC<T> &v, action_t<T> f)  {
    VEC<T> tmp;
    for (auto e : v) {
        ELEM<T> tmpE;
        for (auto i :e ) 
            tmpE.push_back (f(i)) ;
        tmp.push_back(tmpE);
    }
    return tmp;
}

template<class T>
ELEM<T> reduce( VEC<T> &v, map_t<T> f, ELEM<T> ident) {
    ELEM<T> tmp = ident;
    for (auto e : v) {
           for (auto i=0; i < tmp.size(); i++) tmp[i] = f(tmp[i],e[i]);
    }
    return tmp;
}

int main()
{
    VEC<int> v;
    initVec(v, ELEM<int>{1,2,3,4});
    VEC<int> w;
    initVec(w, ELEM<int>{-1,3,-3,4});
    printVec(v);
    std::cout << std::string(10,'*')<< std::endl;
    printVec(w);
    std::cout << std::string(10,'*')<< std::endl;
    VEC<int> z = zip (v,w);
    printVec(z);
    std::cout << std::string(10,'*')<< std::endl;
    VEC<int> x = zip(z,z);
    printVec(x);
    std::cout << std::string(10,'*')<< std::endl;
    VEC<int> a = generate(10,f); // f is a function that squares
    printVec(a);
    VEC<int> y = filter(w,g) ; // g is a bool function that returns true if arg > 0
    printVec(y); 
    VEC<int> u = map(w,h) ; // h is like g but returns 1 or 0
    printVec(u); 
    ELEM<int> e = reduce(u,k,ELEM<int>{0});
    printElem(e);
    
    std::cout << std::endl << std::string(10,'$')<< std::endl;    
    VEC<std::string> ws;
    initVec(ws, ELEM<std::string>{"hello","there","franco","carlacci"});   
    printVec(ws);
    ELEM<std::string> es = reduce(ws,k,ELEM<std::string>{""});
    printElem(es);
    
    VEC<char> wc;
    initVec(wc, ELEM<char>{'A'}); 
    std::cout << std::endl << std::string(10,'$')<< std::endl; 
    printVec(wc);
    ELEM<char> ec = reduce(wc,k,ELEM<char>{' '});
    std::cout << std::endl << std::string(10,'$')<< std::endl;
    printElem(ec);
    
    return 0;
}
