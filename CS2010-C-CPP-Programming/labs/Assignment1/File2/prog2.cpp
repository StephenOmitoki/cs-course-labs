#include <iostream>


int x1 = 5;
char *x2[] = {"1 message", "2 message", "3 message"};
float x3 = 4.500;

static float localvar = 0.0;

float fn1 (int a, int b) {
	std::cout << "in fn1 a = " << a << ",  b" << b << std::endl;
	return 3.0;

}

void fn2(char a) {
	std::cout << "in fn2 a = " << a << std::endl;
}