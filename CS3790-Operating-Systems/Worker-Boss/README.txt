Stephen Omitoki

Overview:
This program demonstrates a simple boss-worker model. The boss process divides the task of finding prime numbers up to a specified upper bound among multiple worker processes. Each worker process calculates the prime numbers in its assigned range and prints them to the terminal.

How to run:

Compile the programs: 

g++ worker.cpp -o worker -lm
g++ boss.cpp -o boss -lm

Run the worker program from the terminal with two command line arguments

./worker 1 10

It should print Primes : 2 3 5 7

Run the boss program from the terminal with two command line arguments

./boss 4 100 where 4 is the number of workers and 100 is the upper bound of the primes that are to be found.

Files:

boss.cpp: contains the boss source code, which divides the work and create worker processes.
worker.cpp: contains the worker source code, which calculates and prints primes in a given range.


