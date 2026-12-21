#include <iostream>
#include <unistd.h>   // fork()
#include <sys/wait.h> // wait()



int main() {






// 	int pipefd[2];
// 	pipe(pipefd); // simple communication channel

// 	pid_t pid = fork();

// 	if (pid == 0) {
// 		// Child process
// 		std::cout << "Child: Waiting for parent message...\n";
// 		char buf;
// 		read(pipefd[0], &buf, 1); // waits for parent
// 		std::cout << "Child: Got message.\n";
// 	} else {
// 		// Parent process
// 		std::cout << "Parent: Waiting for child to finish...\n";
// 		wait(nullptr); // waits for child
// 		std::cout << "Parent: Child finished.\n";
// 	}


















	pid_t pid = fork();

	if (pid == 0) {
		// Child process
		std::cout << "Child: I am working...\n";
		sleep(2); // simulate work
		std::cout << "Child: I am done.\n";
	} else {
		// Parent process
		std::cout << "Parent: Waiting for child to finish...\n";
		wait(nullptr); // parent waits
		std::cout << "Parent: Child finished, I can continue.\n";
	}

	return 0;
}
