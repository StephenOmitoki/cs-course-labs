#include <iostream>

void get_uid (int *u) {
	*u = 10;
	return;
}

int foo() {
	int userid;
	get_uid (&userid);
	return userid;
}
int main()
{
	std::cout<< foo();

	return 0;
}