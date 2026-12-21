#ifndef MEMORY_SIM_H
#define MEMORY_SIM_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <utility>
#include <climits>

// Constants
const int MIN_LEASE = 40;
const int MAX_LEASE = 70;
const int MIN_SIZE = 50;
const int MAX_SIZE = 350;
const int TIME_LIMIT = 1000;
const int REQUEST_INTERVAL = 10;
const int MEMORY_SIZE = 1000;

// Type definitions
using range = std::pair<int, int>; // {start, size}
using alloc = std::pair<range, int>; // {allocated range, lease expiry}

// Function declarations
void generateRequest(std::vector<range>& freeList, std::vector<alloc>& allocatedList,
                     int clock, int& totalRequests, int& satisfiedRequests,
                     int& unsatisfiedRequests, int& mergeCount);

void checkExpiredLeases(std::vector<range>& freeList, std::vector<alloc>& allocatedList, int clock);

void mergeFreeList(std::vector<range>& freeList);

void printStatistics(const std::vector<range>& freeList, const std::vector<alloc>& allocatedList,
                     int totalRequests, int satisfiedRequests, int unsatisfiedRequests,
                     int smallestBlock, int largestBlock, double avgBlockSize,
                     int shortestLease, int longestLease, double avgLeaseDuration, int mergeCount);

#endif
