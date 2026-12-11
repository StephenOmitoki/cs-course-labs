/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include "memorysim.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{

	srand (1); // seed random generator

	vector<range> freeList = { {0, MEMORY_SIZE} }; // start with 100% free memory
	vector<alloc> allocatedList;                    // empty at start

	int clock = 0;                  // keeps track of simulation time
	int totalRequests = 0;          // count how many requests were made
	int satisfiedRequests = 0;      // count how many were successful
	int unsatisfiedRequests = 0;    // count how many failed
	int mergeCount = 0;             // how many free-space merges happened

	int smallestBlock = 999999;     // start large so first block is smaller
	int largestBlock = -1;          // start tiny so first block is bigger
	int shortestLease = 999999;     // same as above
	int longestLease = -1;

	double totalBlockSize = 0;      // used to compute average block size
	double totalLeaseDuration = 0;  // used to compute average lease time

	// simulation loop
	while (clock <= TIME_LIMIT)
	{
		checkExpiredLeases(freeList, allocatedList, clock);  // remove expired blocks

		if (clock % REQUEST_INTERVAL == 0)                   // time to generate a request
		{
			generateRequest(freeList, allocatedList, clock,
			                totalRequests, satisfiedRequests,
			                unsatisfiedRequests, mergeCount,
			                smallestBlock, largestBlock,
			                totalBlockSize,
			                shortestLease, longestLease,
			                totalLeaseDuration);
		}

		clock++;        // move forward in time
	}

	// compute averages
	double avgBlockSize = (satisfiedRequests > 0)
	                      ? (totalBlockSize / satisfiedRequests)
	                      : 0;

	double avgLeaseDuration = (satisfiedRequests > 0)
	                          ? (totalLeaseDuration / satisfiedRequests)
	                          : 0;

	// print final simulation results
	printResults(freeList, allocatedList,
	             totalRequests, satisfiedRequests, unsatisfiedRequests,
	             smallestBlock, largestBlock, avgBlockSize,
	             shortestLease, longestLease, avgLeaseDuration,
	             mergeCount);

	return 0;
}
