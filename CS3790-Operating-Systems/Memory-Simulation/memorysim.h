#ifndef MEMORY_SIM_H
#define MEMORY_SIM_H

#include <vector>
#include <utility>
using namespace std;

#define MEMORY_SIZE 1000       // total memory space available
#define MIN_SIZE 50            // smallest block size a request can ask for
#define MAX_SIZE 350           // biggest block size a request can ask for
#define MIN_LEASE 40           // smallest time a block stays allocated
#define MAX_LEASE 70           // biggest time a block stays allocated
#define TIME_LIMIT 1000        // how long the simulation runs
#define REQUEST_INTERVAL 10    // how often a request appears


using range = pair<int,int>;
using alloc = pair<range,int>;


void generateRequest(vector<range>& freeList,
                     vector<alloc>& allocatedList,
                     int clock,
                     int& totalRequests,
                     int& satisfiedRequests,
                     int& unsatisfiedRequests,
                     int& mergeCount,
                     int& smallestBlock,
                     int& largestBlock,
                     double& totalBlockSize,
                     int& shortestLease,
                     int& longestLease,
                     double& totalLeaseDuration);

void checkExpiredLeases(vector<range>& freeList,
                        vector<alloc>& allocatedList,
                        int clock);

void mergeFreeList(vector<range>& freeList);

void printResults(const vector<range>& freeList,
                  const vector<alloc>& allocatedList,
                  int totalRequests,
                  int satisfiedRequests,
                  int unsatisfiedRequests,
                  int smallestBlock,
                  int largestBlock,
                  double avgBlockSize,
                  int shortestLease,
                  int longestLease,
                  double avgLeaseDuration,
                  int mergeCount);

#endif
