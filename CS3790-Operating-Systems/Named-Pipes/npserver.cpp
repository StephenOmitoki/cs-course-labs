// C program to implement one side of FIFO
// This side reads first, then reads
#include <cstdio>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

using namespace std;
using COMMAND = vector<string>;


int main()
{
	int fd1;

	// FIFO file path
	char * myfifo = "/tmp/myfifo";

	// Creating the named file(FIFO)
	// mkfifo(<pathname>,<permission>)
	mkfifo(myfifo, 0666);

	char str1[80], str2[80];
	while (1)
	{
		COMMAND request;
		//  parse input
		//
		fd1 = open(myfifo,O_RDONLY);
		int nbytes = read(fd1, str1, 80);

		str1[nbytes] = '\0';
		string s(str1), token;
		stringstream sstr(s);
		while ( getline(sstr,token,' '))
			request.push_back(token);

		close(fd1);
		cout << str1 << endl;
		fd1 = open(myfifo,O_WRONLY);

		string response;
		if (request[0] !="RANGE")
			response = "unknown request";
		else {
			response= "primes between " + request[1] +
			          " and " + request[2] + " are : " +
			          string(2048,'a') + "EOF";
		}
		write(fd1, response.c_str(), response.length()+1);
		close(fd1);
	}
return 0;
}
