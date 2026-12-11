#include <stdio.h> //for input/output functions like perror()
#include <stdlib.h> // for exit()
#include <signal.h> //for signal handling (SIGALRM, SIGSTOP, SIGCONT)
#include <sys/types.h> //for pid_t type
#include <unistd.h> //for fork(), execl(), sleep(), alarm(), kill()

#define NUM_JOBS 3       // number of child processes
#define TIME_SLICE 3     // seconds per process

int pids[NUM_JOBS]; //stores the pids of the children
int current = 0; //keeps track of which child process is currently running
struct sigaction newhandler, oldhandler; //used to define a custom signal handler
sigset_t sig; //signal mask structure to block/unblock signals

// signal handler – runs when timer goes off
void schedule(int code) {
    kill(pids[current], SIGSTOP);   // stop current process
    current = (current + 1) % NUM_JOBS; // go to next process
    kill(pids[current], SIGCONT);   // continue next process
    alarm(TIME_SLICE);              // reset the timer
}

// parent scheduler
int main() {
    sigemptyset(&sig); //initialize signal set to empty
    newhandler.sa_handler = schedule; //set custom handler function
    newhandler.sa_mask = sig; //no signals blocked during handler execution
    newhandler.sa_flags = 0; //no special behaviour flags

    if (sigaction(SIGALRM, &newhandler, &oldhandler) == -1) { //install new handler for SIGALRM 
        perror("sigaction"); //print error if installation fails
        exit(1); //terminate program if setup fails
    }

    // children
    for (int i = 0; i < NUM_JOBS; i++) {
        if ((pids[i] = fork()) == 0) { // fork a new child process
            char symbol = 'A' + i;  // ABC  because NUM_JOBS is defined as 3
            char arg[2] = {symbol, '\0'}; //make it a string
            execl("./period", "./period", arg, (char *)NULL); //replace child with period program
            perror("execl failed"); //print error if execl fails
            exit(1); //terminate if execl fails
        }
    }

    // give first child control
    sleep(1);               // wait for all to start
    for (int i = 1; i < NUM_JOBS; i++) kill(pids[i], SIGSTOP); //stop all but the first child
    alarm(TIME_SLICE); //start the scheduling timer

    while (1) pause();      // wait for signals
    return 0;
}
