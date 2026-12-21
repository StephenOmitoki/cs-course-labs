	int p = 0, q =0;

#include <sys/types.h>
#include <iostream>
#include <unistd.h>
#include <stdio.h>


int main(int argc, char* argv[])
{
//pid_t pid;
// 	int x = 1; // A variable to demonstrate copying

// 	pid = fork(); // The Magic Line!

// 	if (pid < 0) {
// 		// Error occurred
// 		fprintf(stderr, "Fork failed!\n");
// 		return 1;
// 	} else if (pid == 0) {
// 		// This block is executed ONLY by the CHILD process
// 		x = 999; // The child changes its own copy of x
// 		printf("Child: My PID is %d. My parent's PID is %d. x is %d\n", getpid(), getppid(), x);
// 	} else {
// 		// This block is executed ONLY by the PARENT process
// 		// 'pid' here contains the child's PID
// 		printf("Parent: My PID is %d. I just created a child with PID %d. x is %d\n", getpid(), pid, x);
// 	}

// 	// Both parent and child will execute this line after the if-else
// 	printf("Process %d says: This line is printed by both! (x=%d)\n", getpid(), x);
// 	return 0;



// 	int pid=0;
// 	if(pid=fork()) pid= fork();
// 	else fork();


// 	std::cout << pid << " ";

// 	int pid;
// 	pid = fork();
// 	if (pid) pid = fork();
// 	fork();
// 	std::cout << pid << " ";

// 	int pid;
// 	pid = fork();

// 	if (pid) {
// 		pid = fork();
// 	};
// 	fork();
// 	std::cout << pid << " ";
// 	return 0;

// 	int pid;
// 	fork();
// 	fork();
// 	std::cout << pid << " " ;

// 	if (fork())
// 		std::cout<< "hello\n";
// 	else
// 	std::cout << "goodbye\n";


// 	pid_t pid;
// 	pid=fork();

// 	if (pid< 0) {
// 		fprintf(stderr, "Fork failed");
// 		return -1;
// 	}
// 	else if (pid ==0) {
// 		execlp("bin/ls", "ls", NULL);
// 	}
// 	else {
// 		wait(NULL);
// 		printf("Child Complete");
// 	}










	int p = 0, q =0;
	
	p = fork();
	q = fork();
	if(p ==0 && q ==0) fork();

	std::cout << p << " " << q << " ";
















// 	int pid=0;

// 	/*pid = */fork();
// 	if (!pid)std::cerr << '<' << pid << '>' << std::flush;
// 	/*pid = */fork();
// 	if (!pid)std::cerr << '<' << pid << '>' << std::flush;





// 		pid = fork();
// 		if (pid)std::cerr << '<' << pid << '>' << std::flush;

// 	return 0;
}