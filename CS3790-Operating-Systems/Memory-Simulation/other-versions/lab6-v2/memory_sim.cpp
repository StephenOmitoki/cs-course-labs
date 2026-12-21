#include "memory_sim.h"

void generateRequest(std::vector<range>& freeList, std::vector<alloc>& allocatedList,
                     int clock, int& totalRequests, int& satisfiedRequests,
                     int& unsatisfiedRequests, int& mergeCount) {
    totalRequests++;

    // Randomly generate block size and lease duration
    int blockSize = rand() % (MAX_SIZE - MIN_SIZE + 1) + MIN_SIZE;
    int leaseDuration = rand() % (MAX_LEASE - MIN_LEASE + 1) + MIN_LEASE;
    int leaseExpiry = clock + leaseDuration;

    // Find a suitable block in the free list
    for (auto it = freeList.begin(); it != freeList.end(); ++it) {
        if (it->second >= blockSize) {
            satisfiedRequests++;

            // Allocate memory
            range allocated = {it->first, blockSize};
            allocatedList.push_back({allocated, leaseExpiry});

            // Update the free list
            it->first += blockSize;
            it->second -= blockSize;
            if (it->second == 0) {
                freeList.erase(it);
            }
            return;
        }
    }

    // If no suitable block is found, mark the request as unsatisfied
    unsatisfiedRequests++;
    mergeFreeList(freeList);
    mergeCount++;
}

void checkExpiredLeases(std::vector<range>& freeList, std::vector<alloc>& allocatedList, int clock) {
    // Remove expired leases and add them back to the free list
    for (auto it = allocatedList.begin(); it != allocatedList.end();) {
        if (it->second <= clock) {
            freeList.push_back(it->first);
            it = allocatedList.erase(it);
        } else {
            ++it;
        }
    }

    // Merge the free list to consolidate adjacent blocks
    mergeFreeList(freeList);
}

void mergeFreeList(std::vector<range>& freeList) {
    // Sort the free list by starting address
    std::sort(freeList.begin(), freeList.end());

    // Merge adjacent free blocks
    for (size_t i = 0; i < freeList.size() - 1; ++i) {
        if (freeList[i].first + freeList[i].second == freeList[i + 1].first) {
            freeList[i].second += freeList[i + 1].second;
            freeList.erase(freeList.begin() + i + 1);
            --i; // Recheck current index after merge
        }
    }
}

void printStatistics(const std::vector<range>& freeList, const std::vector<alloc>& allocatedList,
                     int totalRequests, int satisfiedRequests, int unsatisfiedRequests,
                     int smallestBlock, int largestBlock, double avgBlockSize,
                     int shortestLease, int longestLease, double avgLeaseDuration, int mergeCount) {
    std::cout << "Free Memory Blocks:\n";
    for (const auto& r : freeList) {
        std::cout << "[" << r.first << "," << r.second << "] ";
    }
    std::cout << "\n\n";

    std::cout << "Allocated Memory Blocks:\n";
    for (const auto& a : allocatedList) {
        std::cout << "Start: " << a.first.first 
                  << ", Size: " << a.first.second 
                  << ", Expires: " << a.second << "\n";
    }
    std::cout << "\n";

    std::cout << "Simulation Report:\n";
    std::cout << "Total Requests: " << totalRequests << "\n";
    std::cout << "Satisfied Requests: " << satisfiedRequests << "\n";
    std::cout << "Unsatisfied Requests: " << unsatisfiedRequests << "\n";
    std::cout << "Block Size-Min: " << smallestBlock << "\n";
    std::cout << "Block Size-Max: " << largestBlock << "\n";
    std::cout << "Block Size-Avg: " << avgBlockSize << "\n";
    std::cout << "Lease Duration-Min: " << shortestLease << "\n";
    std::cout << "Lease Duration-Max: " << longestLease << "\n";
    std::cout << "Lease Duration-Avg: " << avgLeaseDuration << "\n";
    std::cout << "Number of Merges: " << mergeCount << "\n";
}
