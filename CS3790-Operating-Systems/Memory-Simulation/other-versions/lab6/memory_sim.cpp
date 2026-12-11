#include "memory_sim.h"

void generateRequest(std::vector<range>& freeList, std::vector<alloc>& allocatedList, 
                     int clock, int& totalRequests, int& satisfiedRequests, 
                     int& unsatisfiedRequests, int& mergeCount) {
    totalRequests++;

    int blockSize = rand() % (MAX_SIZE - MIN_SIZE + 1) + MIN_SIZE;
    int leaseDuration = rand() % (MAX_LEASE - MIN_LEASE + 1) + MIN_LEASE;
    int leaseExpiry = clock + leaseDuration;

    for (auto it = freeList.begin(); it != freeList.end(); ++it) {
        if (it->second >= blockSize) {
            satisfiedRequests++;

            range allocated = {it->first, blockSize};
            allocatedList.push_back({allocated, leaseExpiry});

            it->second -= blockSize;
            it->first += blockSize;

            if (it->second == 0) freeList.erase(it);
            return;
        }
    }

    unsatisfiedRequests++;
    mergeFreeList(freeList);
    mergeCount++;
}

void checkExpiredLeases(std::vector<range>& freeList, std::vector<alloc>& allocatedList, int clock) {
    while (!allocatedList.empty() && allocatedList.front().second <= clock) {
        range expired = allocatedList.front().first;
        allocatedList.erase(allocatedList.begin());

        freeList.push_back(expired);
        std::sort(freeList.begin(), freeList.end());
    }
}

void mergeFreeList(std::vector<range>& freeList) {
    std::sort(freeList.begin(), freeList.end());

    for (size_t i = 0; i < freeList.size() - 1; ++i) {
        if (freeList[i].first + freeList[i].second == freeList[i + 1].first) {
            freeList[i].second += freeList[i + 1].second;
            freeList.erase(freeList.begin() + i + 1);
            --i;
        }
    }
}

void printStatistics(const std::vector<range>& freeList, const std::vector<alloc>& allocatedList, 
                     int totalRequests, int satisfiedRequests, int unsatisfiedRequests, 
                     int smallestBlock, int largestBlock, double avgBlockSize, 
                     int shortestLease, int longestLease, double avgLeaseDuration, int mergeCount) {
    std::cout << "Simulation Results:\n";
    std::cout << "Total Requests: " << totalRequests << "\n";
    std::cout << "Satisfied Requests: " << satisfiedRequests << "\n";
    std::cout << "Unsatisfied Requests: " << unsatisfiedRequests << "\n";
    std::cout << "Smallest Block Size: " << smallestBlock << "\n";
    std::cout << "Largest Block Size: " << largestBlock << "\n";
    std::cout << "Average Block Size: " << avgBlockSize << "\n";
    std::cout << "Shortest Lease: " << shortestLease << "\n";
    std::cout << "Longest Lease: " << longestLease << "\n";
    std::cout << "Average Lease Duration: " << avgLeaseDuration << "\n";
    std::cout << "Merges Performed: " << mergeCount << "\n";

    std::cout << "\nFree List at End:\n";
    for (const auto& r : freeList)
        std::cout << "Start: " << r.first << ", Size: " << r.second << "\n";

    std::cout << "\nAllocated List at End:\n";
    for (const auto& a : allocatedList)
        std::cout << "Start: " << a.first.first << ", Size: " << a.first.second 
                  << ", Lease Expiry: " << a.second << "\n";
}
