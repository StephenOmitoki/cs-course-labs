/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include "memory_sim.h"
#include <climits> // For INT_MAX and INT_MIN

int main() {
    srand(static_cast<unsigned>(time(0))); // Seed for random number generation

    long int clock = 0;
    int totalRequests = 0, satisfiedRequests = 0, unsatisfiedRequests = 0, mergeCount = 0;

    // Initialize block and lease statistics
    int smallestBlock = INT_MAX, largestBlock = INT_MIN;
    int shortestLease = INT_MAX, longestLease = INT_MIN;
    double totalBlockSize = 0, totalLeaseDuration = 0;

    // Memory lists
    std::vector<range> freeList = {{0, MEMORY_SIZE}}; // Start with all memory as free
    std::vector<alloc> allocatedList;

    while (++clock <= TIME_LIMIT) {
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
                smallestBlock = std::min(smallestBlock, blockSize);
                largestBlock = std::max(largestBlock, blockSize);
                totalBlockSize += blockSize;

                // Update lease statistics
                shortestLease = std::min(shortestLease, leaseDuration);
                longestLease = std::max(longestLease, leaseDuration);
                totalLeaseDuration += leaseDuration;
            }
        }
    }

    // Compute averages
    double avgBlockSize = totalRequests ? totalBlockSize / totalRequests : 0;
    double avgLeaseDuration = totalRequests ? totalLeaseDuration / totalRequests : 0;

    // Print simulation results
    printStatistics(freeList, allocatedList, totalRequests, satisfiedRequests, unsatisfiedRequests, 
                    smallestBlock, largestBlock, avgBlockSize, 
                    shortestLease, longestLease, avgLeaseDuration, mergeCount);

    return 0;
}
