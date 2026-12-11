# CS3790 · Operating Systems

C++ systems programs for Linux, run on Ubuntu (WSL).

```
Bankers/                 Banker's algorithm for deadlock avoidance (input.txt is the sample state)
Memory-Simulation/       Memory management simulation (other-versions/lab6 is the Lab 6 copy)
Round-Robin-Scheduler/   Round-robin scheduling with fork, SIGALRM, SIGSTOP and SIGCONT
Worker-Boss/             A boss process that splits a prime search across worker processes
                         (fork and execl); sample-output/ has each worker's primes
Named-Pipes/             Client and server talking over named pipes (FIFOs)
RJE-Server/              Remote Job Execution over named pipes with hashed-password login:
                         create_passwd.cpp builds the user file, rje_server.cpp is a second
                         version of the server. The full project is in
                         https://github.com/StephenOmitoki/rjeserver
```

Build with `g++ file.cpp -o prog` (add `-lcrypt` for the RJE programs).
