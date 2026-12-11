#include <iostream>  
#include <utility> // needed for pair
#include <vector>
#include <algorithm>
#include <cstdlib>

#define DEBUG 0

using namespace std;

using stats = enum  { totReq,satReq,unSatReq,minBlock,maxBlock,avgBlock,numMerge,minLease,maxLease,avgLease };
vector<int> statVect(avgLease+1,0);

const int MIN_LEASE = 40;
const int MAX_LEASE = 70;
const int MIN_SIZE = 50;
const int MAX_SIZE = 350;
const int TIME_LIMIT = 1000;
const int REQUEST_INTERVAL = 10;
const int MEMORY_SIZE = 1000; 



using range = pair<int,int>;
using freelist_t = vector <range>;
using alloc = pair <range,int>;
using alloclist_t = vector<alloc>;

void printFree(freelist_t &f) {
    std::cout << "Free List\n";
    for (auto e :f)
    {
        auto [start,size] = e;
        std::cout << "[" << start << "," << size << "]";
    }
    std::cout << endl;
}

void printAlloc (alloclist_t &a) {
    std::cout << "Alloc List\n";
    for (auto e :a)
    {
        auto [r,lease] = e;
        auto [start,size] = r;
        std::cout << "[ (" << start << "," << size << ")," << lease << "]";
    }
    std::cout << endl;
}

bool comp(const range&a, const range &b) {
    return a.first > b.first;
}

bool comp1(const alloc&a, const alloc &b) {
    return a.second > b.second;
}

range findFirst(freelist_t &f, int memsize) {
    range tmp{-1,-1};
    for (auto r = f.rbegin(); r != f.rend(); ++r) {
        auto &[start,size] = *r;
        if ( size > memsize ) {
            tmp.first = start;
            tmp.second = memsize;
            start += memsize;
            size -= memsize;
            return tmp;
        } 
    }
    return tmp;
}

void checkLeaseExpiry(freelist_t &f,alloclist_t &a,int clock){
    while (!a.empty() && a.back().second == clock) {
        f.push_back(a.back().first);
        a.pop_back();
    }
    sort(f.begin(),f.end(),comp);
}

void mergeBlocks(freelist_t &f) {
    freelist_t tmp;
    tmp.push_back(f.back());
#if DEBUG
    std::cout << "IN premerge\n";
    printFree(tmp);
    std::cout << "OUT premerge\n";
#endif
    f.pop_back();
    while (!f.empty()) {
        if (tmp.back().first + tmp.back().second == f.back().first) {
            tmp.back().second += f.back().second;
        } else 
            tmp.push_back(f.back());
        f.pop_back();
        
#if DEBUG
        std::cout << "IN merge\n";
        printFree(f);
        printFree(tmp);
        std::cout << "OUT merge\n";
#endif
    }
    f = tmp;
    sort(f.begin(),f.end(),comp);
}
void generateMemoryRequest(freelist_t &f,alloclist_t &a,int clock){
    int memSize = MIN_SIZE + rand() % (MAX_SIZE - MIN_SIZE);
#if DEBUG
        std::cout << "memSize = " << memSize << '\n';
#endif
    auto r = findFirst(f,memSize);
    if ( r.first == -1) {
#if DEBUG
        std::cout << "memSize = " << memSize << " merging...\n";
#endif
        statVect[numMerge]++;
        mergeBlocks(f);
        r = findFirst(f,memSize);
        if ( r.first == -1) { statVect[unSatReq]++; return; }
    }
    int leaseTime = MIN_LEASE + rand() % (MAX_LEASE - MIN_LEASE);
    a.push_back(alloc{r,clock + leaseTime });
    sort(a.begin(),a.end(),comp1);
    
    if (statVect[minLease] > leaseTime) statVect[minLease] = leaseTime;
    if (statVect[maxLease]  < leaseTime) statVect[maxLease] = leaseTime;
    if (statVect[minBlock] > memSize) statVect[minBlock] =memSize;
    if (statVect[maxBlock] < memSize) statVect[maxBlock] =memSize;
    statVect[satReq]++;
}

int main() {
    srand (1);
    
    statVect[minLease] = MAX_LEASE;
    statVect[minBlock] = MAX_SIZE;
    
    range r = make_pair(0,MEMORY_SIZE);
    freelist_t f;
    f.push_back(r);
    alloclist_t a;
    long int clock = 0;
    do {
        if (!(clock % REQUEST_INTERVAL)) {
#if DEBUG
            std::cout << "TIME = " << clock << std::endl;
#endif
            statVect[totReq]++;
            generateMemoryRequest(f,a,clock);
#if DEBUG
            printFree(f);
            printAlloc(a); 
#endif
        }
        checkLeaseExpiry(f,a,clock);

    }
    while ( ++clock <= TIME_LIMIT);
    std::cout << "\n\n";
    std::cout << "total request        --> " << statVect[totReq] <<'\n';
    std::cout << "unsatisfied requests --> " << statVect[unSatReq] <<'\n';
    std::cout << "satisfied requests   --> " << statVect[satReq] <<"\n\n";
    std::cout << "min Block size       --> " << statVect[minBlock] <<'\n';
    std::cout << "max Block size       --> " << statVect[maxBlock] <<'\n';
    std::cout << "avg Block size       --> " << statVect[avgBlock] <<'\n';
    std::cout << "min Lease time       --> " << statVect[minLease] <<'\n';
    std::cout << "max Lease time       --> " << statVect[maxLease] <<'\n';
    std::cout << "avg Lease time       --> " << statVect[avgLease] <<'\n';
    std::cout << "number of Merges     --> " << statVect[numMerge] <<'\n';
    printFree(f);
    printAlloc(a); 
}
