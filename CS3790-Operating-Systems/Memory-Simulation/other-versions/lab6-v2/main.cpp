#include "memory_sim.h"

int main() {
    srand(static_cast<unsigned>(time(0))); // Seed random number generator
    long int clock = 0;
    int totalRequests = 0, satisfiedRequests = 0, unsatisfiedRequests = 0, mergeCount = 0;

    // Initialize block and lease statistics
    int smallestBlock = INT_MAX, largestBlock = INT_MIN;
    int shortestLease = INT_MAX, longestLease = INT_MIN;
    double totalBlockSize = 0, totalLeaseDuration = 0;

    // Memory lists
    std::vector<range> freeList = {{0, MEMORY_SIZE}}; // Start with all memory as free
    std::vector<alloc> allocatedList;

    // Simulation loop
    do {
        clock++;

        // Check and return expired leases
        checkExpiredLeases(freeList, allocatedList, clock);

        // Generate a request at regular intervals
        if (clock % REQUEST_INTERVAL == 0) {
            int prevSatisfiedRequests = satisfiedRequests;

            generateRequest(freeList, allocatedList, clock, totalRequests, satisfiedRequests, unsatisfiedRequests, mergeCount);

            // Update statistics if the request was satisfied
            if (satisfiedRequests > prevSatisfiedRequests) {
                int blockSize = allocatedList.back().first.second;
                int leaseDuration = allocatedList.back().second - clock;

                // Update block statistics
                if (blockSize < smallestBlock) {
                    smallestBlock = blockSize;
                }
                if (blockSize > largestBlock) {
                    largestBlock = blockSize;
                }
                totalBlockSize += blockSize;

                // Update lease statistics
                if (leaseDuration < shortestLease) {
                    shortestLease = leaseDuration;
                }
                if (leaseDuration > longestLease) {
                    longestLease = leaseDuration;
                }
                totalLeaseDuration += leaseDuration;
            }
        }
    } while (clock < TIME_LIMIT);

    // Compute averages
    double avgBlockSize = 0;
    double avgLeaseDuration = 0;
    if (satisfiedRequests > 0) {
        avgBlockSize = totalBlockSize / satisfiedRequests;
        avgLeaseDuration = totalLeaseDuration / satisfiedRequests;
    }

    // Print simulation results
    printStatistics(freeList, allocatedList, totalRequests, satisfiedRequests, unsatisfiedRequests,
                    smallestBlock, largestBlock, avgBlockSize,
                    shortestLease, longestLease, avgLeaseDuration, mergeCount);

    return 0;
}
