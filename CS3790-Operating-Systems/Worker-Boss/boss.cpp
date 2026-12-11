#include <stdio.h>      // For printf and sprintf
#include <stdlib.h>     // For atoi (convert string to int)
#include <sys/types.h>  // For pid_t type (used by fork)
#include <sys/wait.h>   // For wait() function
#include <unistd.h>     // For fork() and execl()

void createWorker(int lower, int upper) {
    pid_t pid = fork(); //create a new process
    if (pid == 0) {
        char lower_str[10], upper_str[10]; 	//buffers to hold string versions of numbers
        
        //convert from int to string for execl func
        sprintf(lower_str, "%d", lower);	
        sprintf(upper_str, "%d", upper);	
        
        execl("./worker", "./worker", lower_str, upper_str, (char *) NULL);	//replace current process with worker
    } else if (pid > 0) { //parent process
        wait(NULL);	//wait for worker to finish
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {	// Check if the user provided exactly two command line arguments
        printf("Usage: %s <number_of_workers> <upper_bound>\n", argv[0]);	//error message
        return 1;
    }

//store args from cli to int(convert)
    int workers = atoi(argv[1]);	//number of worker processes to create
    int uBound = atoi(argv[2]);		// upper bound
    
    int rpWorker = uBound / workers; //each worker's work

//split wokers, execute from lower-upper
    for (int i = 0; i < workers; i++){	
    int lower = i * rpWorker + 1;  //start of the worker's range
    int upper = (i + 1) * rpWorker; //end of the worker's range

    createWorker(lower, upper);	//create woker
}


    return 0;
}