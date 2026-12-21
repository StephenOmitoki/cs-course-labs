#include <iostream>
#include <thread>

void printNumber(int n) {
	std::cout << "Number: " << n << std::endl;
}




int main() {
	std::thread t1(printNumber, 42);
	t1.join();

	std::thread t2([]() {
		std::cout << "Hello from a Lambda thread! " << std::endl;
	});

	t2.join();


	return 0;
}

