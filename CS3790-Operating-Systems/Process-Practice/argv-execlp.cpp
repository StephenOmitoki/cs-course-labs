#include <iostream>
#include <unistd.h>

int main(int argc, char *argv[])
{
// 	printf("argc = %d\n",argc);
// 	for(int i =0; i < argc; i++)
// 		printf("%s\n",argv[i]);

execlp("./prog1","prog","a","b","franco", NULL);
printf("i am here");

	return 0;
}