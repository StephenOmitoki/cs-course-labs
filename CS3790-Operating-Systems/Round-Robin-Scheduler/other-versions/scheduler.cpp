#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

#define NUM_JOBS 3       // number of child processes
#define TIME_SLICE 3     // seconds per process

int pids[NUM_JOBS];
int current = 0;
struct sigaction newhandler, oldhandler;
sigset_t sig;

// signal handler – runs when timer goes off
void schedule(int code) {
    kill(pids[current], SIGSTOP);   // stop current process
    current = (current + 1) % NUM_JOBS; // go to next process
    kill(pids[current], SIGCONT);   // continue next process
    alarm(TIME_SLICE);              // reset the timer
}

// parent scheduler
int main() {
    sigemptyset(&sig);
    newhandler.sa_handler = schedule;
    newhandler.sa_mask = sig;
    newhandler.sa_flags = 0;

    if (sigaction(SIGALRM, &newhandler, &oldhandler) == -1) {
        perror("sigaction");
        exit(1);
    }

    // spawn children
    for (int i = 0; i < NUM_JOBS; i++) {
        if ((pids[i] = fork()) == 0) {
            char symbol = 'A' + i;  // different character for each process
            char arg[2] = {symbol, '\0'};
            execl("./period", "./period", arg, (char *)NULL);
            perror("execl failed");
            exit(1);
        }
    }

    // give first child control
    sleep(1);               // wait for all to start
    for (int i = 1; i < NUM_JOBS; i++) kill(pids[i], SIGSTOP);
    alarm(TIME_SLICE);

    while (1) pause();      // wait for signals
    return 0;
}
