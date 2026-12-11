#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <string>
#include <iostream>

using namespace std;

int main(int argc, char *argv[])
{
	int fd;
	const char * myfifo = "/tmp/myfifo";
	string s;
	char arr1[128];
	{
		// Open FIFO for write only
		fd = open(myfifo, O_WRONLY);
		if (argc == 1)
			getline(cin,s);
		else {
			s = string("RANGE ") +
			    string(argv[1]) +
			    string(" ") +
			    string(argv[2]);
		}
		write(fd, s.c_str(),s.size());
		close(fd);

		// Open FIFO for Read only
		fd = open(myfifo, O_RDONLY);

		// Read from FIFO
		s.clear();
		int bytes_read;
		do {
			bytes_read = read(fd, arr1, sizeof(arr1));
			s += string(arr1,bytes_read);
		} while (bytes_read == sizeof(arr1));
		// Print the read message
		std::cout << "Server said : "  << s << '\n';
		close(fd);
	}
	return 0;
}
