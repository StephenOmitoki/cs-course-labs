# CS3790 · Operating Systems

C++ systems programs for Linux, run on Ubuntu (WSL).

```
Bankers/                 Banker's algorithm for deadlock avoidance (input.txt is the sample state)
Memory-Simulation/       Memory management simulation with a free list, leases and block merging
                         (other-versions/lab6 and lab6-v2 are two Lab 6 copies; lab6-v2 adds
                         memory_manager.cpp)
Round-Robin-Scheduler/   Round-robin scheduling with fork, SIGALRM, SIGSTOP and SIGCONT;
                         README.txt explains how to build and run it
Worker-Boss/             A boss process that splits a prime search across worker processes
                         (fork and execl); sample-output/ has each worker's primes
Named-Pipes/             Client and server talking over named pipes (FIFOs)
RJE-Server/              Remote Job Entry over a named pipe with hashed-password login:
                         create_passwd.cpp builds the user file, rje_server.cpp checks the login
                         and runs the job, rje_client.cpp sends the login and the job.
                         README.txt has the steps; the job program is ../Worker-Boss/worker.cpp.
                         other-versions/ holds an earlier server. The full project is in
                         https://github.com/StephenOmitoki/rjeserver
Simpletron/              Simpletron machine simulator in C++ that loads and runs Simpletron
                         Machine Language programs (add, minus, mod, minmax, gcd, arraysum .sml);
                         other-versions/ holds an earlier simulator
Process-Practice/        fork() and process IDs, a child and parent with separate copies of an
                         array, argv with execlp(), and a parent that waits for its child with
                         wait() (pipe-deadlock.cpp also keeps a commented-out pipe version)
Threads/                 std::thread basics, the start of a POSIX threads sum program
                         (pthreads-sum.cpp, argument checks only, unfinished), and the
                         instructor's threaded Game of Life example (not my own work)
```

Build with `g++ file.cpp -o prog` (add `-lcrypt` for the RJE programs and `-lpthread` for the
thread programs). The password file for the RJE server is not stored here; create it with
`create_passwd`.
