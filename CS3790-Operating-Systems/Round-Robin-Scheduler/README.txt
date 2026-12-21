Stephen Omitoki

Overview:
This program demonstrates a Round-Robin process scheduler using signals. The parent process acts as a scheduler, while multiple child processes each execute a helper program that prints a unique character (A, B, or C). The parent allocates each child a fixed 3-second time slice before pausing it and continuing the next one.


How to run:

Compile both programs.
g++ scheduler.cpp -o scheduler
g++ period.cpp -o period

then run the scheduler program ./scheduler

You should see: 

AAAAAAA
BBBBBBB
CCCCCCC
AAAAAAA
BBBBBBB
...

with each letter running for 3 seconds before switching to the next process.

Files:

scheduler.cpp:
Contains the parent (scheduler) source code.
It creates three child processes, assigns each one a different symbol, and uses SIGSTOP, SIGCONT, and SIGALRM signals to alternate their execution in a round-robin fashion.

period.cpp:
Contains the code for the child program.
It runs an infinite loop printing its assigned character repeatedly, representing a “running process” controlled by the scheduler.
