// rje_client.cpp
#define _XOPEN_SOURCE
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

using namespace std;

const char *myfifo = "/tmp/myfifo";  //path to named pipe, same with one in server


//-----------------------------------------------------------------
// Function: read_response()
// Purpose: reads data from named pipe until no more bytes remain
//-----------------------------------------------------------------

string read_response(int fd) {
    string response;    //string to store message from server
    char buffer[80];    //buffer
    int bytes_read;     //number of bytes read each time
    
    do {
        bytes_read = read(fd, buffer, sizeof(buffer)-1); //read up to 79 bytes
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0'; //80 bytes
            response += string(buffer); //append buffer to response
        }
    } while (bytes_read == sizeof(buffer)-1);       //if buffer is filled, read again
    
    return response; //return complete response
}

//-------------------------------------------------------------------------------------
// Function: main()
// Purpose: Connects to RJE server, authenticates user, and sends command for execution
//-------------------------------------------------------------------------------------

int main(int argc, char *argv[]) {
    if (argc < 4) { //check command line usage
        cerr << "Usage: " << argv[0] << " <username> <password> <command> [args...]" << endl;
        cerr << "Example: " << argv[0] << " alice password123 /bin/ls -l" << endl;
        return 1;
    }
    //get username and password from command line
    string username = argv[1];
    string password = argv[2];
    
    // create the command string for execution
    string exec_cmd = "EXEC";
    for (int i = 3; i < argc; i++) {
        exec_cmd += " " + string(argv[i]);
    }
    
    // hash the password using the same salt 
    const char *salt = "$6$myS4ltStr1ng$";
    char *hash = crypt(password.c_str(), salt);
    

    //check for errors
    if (!hash) {
        perror("crypt");
        return 1;
    }
    //build user command string with username and hashed password
    string user_cmd = "USER " + username + " " + string(hash);
    
    // send user command to server through named pipe
    int fd = open(myfifo, O_WRONLY);  //open named pipe for writing
    if (fd == -1) {
        perror("open write");      //error if named pipe can't be opened
        return 1;
    }
    write(fd, user_cmd.c_str(), user_cmd.length() + 1); //send command
    close(fd);  //close write end of named pipe
    
    // Read authentication response
    fd = open(myfifo, O_RDONLY); //open named pipe for reading
    if (fd == -1) {
        perror("open read");
        return 1;
    }
    
    string response = read_response(fd); //read server reply
    close(fd);
    
    cout << "Server: " << response << endl; //display server message
    //if account is valid
    if (response == "+ACCOUNT VALID") {
        // send exec command to server
        fd = open(myfifo, O_WRONLY);
        if (fd == -1) {
            perror("open write");
            return 1;
        }
        write(fd, exec_cmd.c_str(), exec_cmd.length() + 1);
        close(fd);
        
        // Read execution response
        fd = open(myfifo, O_RDONLY);
        if (fd == -1) {
            perror("open read");
            return 1;
        }
        
        response = read_response(fd); //get final result
        close(fd);
        cout << "Server: " << response << endl; //display servver message
    }
    
    return 0;
}