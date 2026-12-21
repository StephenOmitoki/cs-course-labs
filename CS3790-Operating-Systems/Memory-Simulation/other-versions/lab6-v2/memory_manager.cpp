#include "memory_sim.h"
#include <climits> // For INT_MAX and INT_MIN

int main() {
    srand(1); 

    long int clock = 0;

    // Statistics
    int totalRequests = 0, satisfiedRequests = 0, unsatisfiedRequests = 0, mergeCount = 0;

    int smallestBlock = INT_MAX, largestBlock = INT_MIN;
    int shortestLease = INT_MAX, longestLease = INT_MIN;
    double totalBlockSize = 0, totalLeaseDuration = 0;

    // Memory lists
    std::vector<range> freeList = {{0, MEMORY_SIZE}};
    std::vector<alloc> allocatedList;

    // Main simulation loop
    do {
        // Check for expired leases and return memory to the free list
        checkExpiredLeases(freeList, allocatedList, clock);

        // Generate a memory request at regular intervals
        if (clock % REQUEST_INTERVAL == 0) {
            int prevSatisfiedRequests = satisfiedRequests;

            generateRequest(freeList, allocatedList, clock, totalRequests, satisfiedRequests, unsatisfiedRequests, mergeCount);

            // Update statistics if a request was satisfied
            if (satisfiedRequests > prevSatisfiedRequests) {
                int blockSize = allocatedList.back().first.second;
                int leaseDuration = allocatedList.back().second - clock;

                smallestBlock = std::min(smallestBlock, blockSize);
                largestBlock = std::max(largestBlock, blockSize);
                totalBlockSize += blockSize;

                shortestLease = std::min(shortestLease, leaseDuration);
                longestLease = std::max(longestLease, leaseDuration);
                totalLeaseDuration += leaseDuration;
            }
        }
    } while (++clock < TIME_LIMIT);

    // Compute averages
    double avgBlockSize = totalRequests ? totalBlockSize / totalRequests : 0;
    double avgLeaseDuration = totalRequests ? totalLeaseDuration / totalRequests : 0;

    // Print simulation results
    printStatistics(freeList, allocatedList, totalRequests, satisfiedRequests, unsatisfiedRequests,
                    smallestBlock, largestBlock, avgBlockSize,
                    shortestLease, longestLease, avgLeaseDuration, mergeCount);

    return 0;
}
