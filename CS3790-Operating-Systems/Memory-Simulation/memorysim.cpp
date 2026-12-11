#include "memorysim.h"
#include <iostream>
#include <algorithm>
using namespace std;

/*--------------------------------------------------------------
   generateRequest
   This function creates a new memory request.
   It tries to find a free block large enough.
   If successful, it allocates it.
   If not, it counts as unsatisfied and merges free blocks.
--------------------------------------------------------------*/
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
                     double& totalLeaseDuration)
{
    totalRequests++;                  // count that we got a new request

    int blockSize = (rand() % (MAX_SIZE - MIN_SIZE + 1)) + MIN_SIZE;   // pick a random block size
    int lease = (rand() % (MAX_LEASE - MIN_LEASE + 1)) + MIN_LEASE;    // pick random lease time
    int expiry = clock + lease;                                        // time when block will expire

    bool done = false;              // will become true when satisfied

    // loop through free memory blocks
    for (auto it = freeList.begin(); it != freeList.end(); ++it)
    {
        if (it->second >= blockSize)    // found a big enough block
        {
            satisfiedRequests++;        // count it as satisfied

            range r = {it->first, blockSize};  // make the allocated range
            allocatedList.push_back({r, expiry}); // store allocation

            it->first += blockSize;    // move the start forward
            it->second -= blockSize;   // remaining free size becomes smaller

            if (it->second == 0)       // if nothing left here
                freeList.erase(it);    // remove empty block

            // record smallest and largest block allocated
            if (blockSize < smallestBlock) smallestBlock = blockSize;
            if (blockSize > largestBlock) largestBlock = blockSize;

            totalBlockSize += blockSize;  // add to running total

            // record lease stats
            if (lease < shortestLease) shortestLease = lease;
            if (lease > longestLease) longestLease = lease;

            totalLeaseDuration += lease;  // add to running total

            done = true;                // request finished
            break;                      // stop searching
        }
    }

    if (!done)
    {
        unsatisfiedRequests++;       // mark failure
        mergeFreeList(freeList);     // join free spaces
        mergeCount++;                // count how many merges happened
    }
}

/*--------------------------------------------------------------
   checkExpiredLeases
   This function scans all allocated blocks.
   If a block has reached its expiry time,
   it is returned to the free list.
--------------------------------------------------------------*/
void checkExpiredLeases(vector<range>& freeList,
                        vector<alloc>& allocatedList,
                        int clock)
{
    for (auto it = allocatedList.begin(); it != allocatedList.end();)
    {
        if (it->second <= clock)        // lease expired
        {
            freeList.push_back(it->first);  // return block to free space
            it = allocatedList.erase(it);   // remove from allocated list
        }
        else
        {
            ++it;                         // keep moving if not expired
        }
    }

    mergeFreeList(freeList);             // join neighbours after removals
}

/*--------------------------------------------------------------
   mergeFreeList
   This function joins free blocks that sit beside each other.
   This reduces fragmentation.
--------------------------------------------------------------*/
void mergeFreeList(vector<range>& freeList)
{
    sort(freeList.begin(), freeList.end());   // sort by start position

    for (size_t i = 0; i < freeList.size() - 1; ++i)
    {
        int currentEnd = freeList[i].first + freeList[i].second; // end of block i
        int nextStart = freeList[i+1].first;                     // start of next block

        if (currentEnd == nextStart)     // touching blocks
        {
            freeList[i].second += freeList[i+1].second; // merge sizes
            freeList.erase(freeList.begin() + i + 1);   // delete merged block
            i--;                                       // re-check at same position
        }
    }
}

/*--------------------------------------------------------------
   printResults
   Prints all free blocks, allocated blocks, and summary report.
--------------------------------------------------------------*/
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
                  int mergeCount)
{
    cout << "Free Memory Blocks:\n";
    for (auto& b : freeList)
        cout << "[" << b.first << "," << b.second << "] ";
    cout << "\n";

    cout << "Allocated Memory Blocks:\n";
    for (auto& a : allocatedList)
        cout << "[" << a.first.first << "," << a.first.second << "] ";
    cout << "\n";

    cout << "\nSimulation Report:\n";
    cout << "Total Requests: " << totalRequests << "\n";
    cout << "Satisfied Requests: " << satisfiedRequests << "\n";
    cout << "Unsatisfied Requests: " << unsatisfiedRequests << "\n";
    cout << "Block Size-Min: " << smallestBlock << "\n";
    cout << "Block Size-Max: " << largestBlock << "\n";
    cout << "Block Size-Avg: " << avgBlockSize << "\n";
    cout << "Lease Duration-Min: " << shortestLease << "\n";
    cout << "Lease Duration-Max: " << longestLease << "\n";
    cout << "Lease Duration-Avg: " << avgLeaseDuration << "\n";
    cout << "Number of Merges: " << mergeCount << "\n";
}
