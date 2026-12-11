/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>

// Type aliases for modularity and clarity
using ResourceCount = int;                      
using ResourceVector = std::vector<ResourceCount>;    
using ProcessMatrix = std::vector<ResourceVector>;    

// Function to print all system state information
void dumpCore(const ProcessMatrix& max, const ProcessMatrix& allocation,
              const ProcessMatrix& need, const ResourceVector& available) {
    std::cout << "\n===============================================\n";
    std::cout << "           RESOURCE ALLOCATION STATE           \n";
    std::cout << "===============================================\n";

    // Print MAX matrix
    std::cout << "MAX (Maximum resources each process needs):\n";
    for (const auto& row : max) {
        std::cout << "  [";
        for (ResourceCount val : row) std::cout << std::setw(3) << val << " ";
        std::cout << "]\n";
    }
    std::cout << "-----------------------------------------------\n";

    // Print ALLOCATION matrix
    std::cout << "ALLOCATION (Currently held resources):\n";
    for (const auto& row : allocation) {
        std::cout << "  [";
        for (ResourceCount val : row) std::cout << std::setw(3) << val << " ";
        std::cout << "]\n";
    }
    std::cout << "-----------------------------------------------\n";

    // Print NEED matrix
    std::cout << "NEED (Remaining resources needed):\n";
    for (const auto& row : need) {
        std::cout << "  [";
        for (ResourceCount val : row) std::cout << std::setw(3) << val << " ";
        std::cout << "]\n";
    }
    std::cout << "-----------------------------------------------\n";

    // Print AVAILABLE vector
    std::cout << "AVAILABLE (Free resources):\n";
    std::cout << "  [";
    for (ResourceCount val : available) std::cout << std::setw(3) << val << " ";
    std::cout << "]\n";
    std::cout << "===============================================\n";
}

// Check if system is in Safe State using Banker's Safety Algorithm
bool isSafeState(const ProcessMatrix& allocation, const ProcessMatrix& need,
                 const ResourceVector& available) {
    int numProcesses = allocation.size();
    int numResources = available.size();
    
    std::vector<bool> finished(numProcesses, false);
    ResourceVector work = available; 
    int completed = 0;

    while (completed < numProcesses) {
        bool progress = false;
        
        for (int i = 0; i < numProcesses; ++i) {
            if (!finished[i]) {
                bool canAllocate = true;
                // Check if Need <= Work
                for (int j = 0; j < numResources; ++j) {
                    if (need[i][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    // Pretend to allocate, finish process, and release resources
                    for (int j = 0; j < numResources; ++j) {
                        work[j] += allocation[i][j];
                    }
                    finished[i] = true;
                    progress = true;
                    ++completed;
                }
            }
        }
        // If no process could be finished in this pass, we are in an unsafe state
        if (!progress) {
            return false;
        }
    }
    return true; 
}

// Handle request: Validate -> Tentative Allocate -> Safety Check -> Commit/Rollback
bool handleRequest(int process, const ResourceVector& request, ProcessMatrix& allocation,
                   ProcessMatrix& need, ResourceVector& available) {
    int numResources = available.size();

    // 1. Check validity (Request <= Need)
    for (int i = 0; i < numResources; ++i) {
        if (request[i] > need[process][i]) {
            std::cout << "ERROR: Request exceeds NEED for resource " << i << ". Request unacceptable.\n";
            return false;
        }
    }

    // 2. Check availability (Request <= Available)
    for (int i = 0; i < numResources; ++i) {
        if (request[i] > available[i]) {
            std::cout << "ERROR: Request exceeds AVAILABLE for resource " << i << ". Process must wait (Denied).\n";
            return false;
        }
    }

    std::cout << "Request is acceptable. Checking safety...\n";

    // 3. Tentative Allocation
    for (int i = 0; i < numResources; ++i) {
        available[i] -= request[i];
        allocation[process][i] += request[i];
        need[process][i] -= request[i];
    }

    // 4. Safety Check
    if (isSafeState(allocation, need, available)) {
        std::cout << "SAFE STATE: Request granted.\n";
        return true;
    } else {
        std::cout << "UNSAFE STATE: Request denied. Rolling back.\n";
        // 5. Rollback
        for (int i = 0; i < numResources; ++i) {
            available[i] += request[i];
            allocation[process][i] -= request[i];
            need[process][i] += request[i];
        }
        return false;
    }
}

bool initializeSystem(const std::string& filename, int& numProcesses, int& numResources,
                      ProcessMatrix& max, ProcessMatrix& allocation,
                      ProcessMatrix& need, ResourceVector& available) {
    std::ifstream inputFile(filename);
    if (!inputFile) {
        std::cerr << "Error: Unable to open file '" << filename << "'.\n";
        return false;
    }

    inputFile >> numProcesses >> numResources;
    if (numProcesses <= 0 || numResources <= 0) {
        std::cerr << "Error: Invalid dimensions in file.\n";
        return false;
    }

    // Resize matrices
    max.resize(numProcesses, ResourceVector(numResources));
    allocation.resize(numProcesses, ResourceVector(numResources, 0)); // Start with 0 allocation
    need.resize(numProcesses, ResourceVector(numResources));
    available.resize(numResources);

    // Read MAX
    for (int i = 0; i < numProcesses; ++i) {
        for (int j = 0; j < numResources; ++j) {
            inputFile >> max[i][j];
        }
    }

    // Read AVAILABLE
    for (int i = 0; i < numResources; ++i) {
        inputFile >> available[i];
    }

    inputFile.close();

    // Calculate initial NEED
    for (int i = 0; i < numProcesses; ++i) {
        for (int j = 0; j < numResources; ++j) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    return true;
}

int main() {
    int numProcesses, numResources;
    ProcessMatrix max, allocation, need;
    ResourceVector available;

    if (!initializeSystem("input.txt", numProcesses, numResources, max, allocation, need, available)) {
        return 1; 
    }

    while (true) {
        dumpCore(max, allocation, need, available);

        std::cout << "\nSelect Process ID (0 to " << numProcesses - 1 << ") or -1 to quit: ";
        int process;
        if (!(std::cin >> process)) {
             std::cout << "Invalid input. Exiting.\n";
             break;
        }

        if (process == -1) break;

        if (process < 0 || process >= numProcesses) {
            std::cout << "Invalid process number. Please try again.\n";
            continue;
        }

        ResourceVector request(numResources);
        std::cout << "Enter request vector (" << numResources << " integers): ";
        bool validInput = true;
        for (int i = 0; i < numResources; ++i) {
            std::cin >> request[i];
            if (request[i] < 0) validInput = false;
        }

        if (!validInput) {
             std::cout << "Invalid request: Cannot request negative resources.\n";
             continue;
        }

        handleRequest(process, request, allocation, need, available);
    }

    std::cout << "\nFinal System State:\n";
    dumpCore(max, allocation, need, available);
    std::cout << "Terminating.\n";
    return 0;
}
