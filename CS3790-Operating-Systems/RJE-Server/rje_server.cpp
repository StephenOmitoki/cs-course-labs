// rje_server.cpp
#define _XOPEN_SOURCE
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unordered_map>

using namespace std;
using COMMAND = vector<string>; //type alias to represent a parsed command

const char *myfifo = "/tmp/myfifo"; //path to the named pipe
const char *passwd_file = "passwd.txt"; //path to the password file

unordered_map<string, string> users; //stores username and password pairs

// Load user database from file
bool load_user_db() {
	ifstream file(passwd_file);     //if file is not open, return an error
	if (!file.is_open()) {
		cerr << "Error: Cannot open password file: " << passwd_file << endl;
		return false;
	}

	string line;
	while (getline(file, line)) {   //read each line of the file
		size_t pos = line.find(':'); //find : which separates username and hash
		if (pos != string::npos) {  //check that : exists
			string username = line.substr(0, pos); //extract username 
			string hash = line.substr(pos + 1); //extract hash
			users[username] = hash; //store username and hash in the map
		}
	}
	file.close(); //close file
	return true; // return true to the caller to indicate database loaded succesfully
}

// Parse command from named pipe
COMMAND parseCmd() {
	int fd1;               //file descriptor for the named pipe
	char str1[80];       //buffer to store data read
	COMMAND request;   //vector of string to store parsed command

	fd1 = open(myfifo, O_RDONLY);  //open named pipe for read only
	if (fd1 == -1) {         //check if failed 
		perror("open read"); //return error message
		return request;      //return empty request
	}

	int nbytes = read(fd1, str1, sizeof(str1)-1); //read data from named pipe
	if (nbytes > 0) {             //if some bytes are read
		str1[nbytes] = '\0';      //null terminate the C sytle string
		string s(str1), token;    //Convert to C++ string and declare token
		stringstream sstr(s);     //split string
		while (getline(sstr, token, ' ')) {   //split string into tokens using spaces
			request.push_back(token);    //add to token to the vector
		}
	}
	close(fd1);  //close named pipe
	return request; //return the parsed command as a vector of strings
}

// Send response through named pipe
void Respond(const string& response) {
	int fd1 = open(myfifo, O_WRONLY);    //open named pipe for writing
	if (fd1 == -1) {               //check if opening failed
		perror("open write");      //error message
		return;         //exit function
	} 
	write(fd1, response.c_str(), response.length() + 1); //write string and include the null terminator
	close(fd1); //close the named pipe after writing
}

// Authenticate user
bool authenticate_user(const string& username, const string& password_hash) { //by checking username and password hash
    auto it = users.find(username); //look up the username in the users map
    if (it == users.end()) { //if username isn't found
        return false;        //authetication fails
    }

    
    return password_hash == it->second; // return true if hash matches, false if it doesn't
}


// Execute command received from the client
bool execute_command(const COMMAND& cmd, pid_t& pid) {
	if (cmd.size() < 2 || cmd[0] != "EXEC") { //process if command starts with exec and has at least one argument
		return false; //return false if otherwise
	}

	pid = fork(); //forka new process
	if (pid == 0) {
		// Child process
		vector<char*> args;
		for (size_t i = 1; i < cmd.size(); i++) {
			args.push_back(const_cast<char*>(cmd[i].c_str())); //convert each string to char*
		}
		args.push_back(nullptr); // add /0 to the vector of char*

		execvp(args[0], args.data()); //execute the command

		// If execvp fails, exit child process with failure
		exit(EXIT_FAILURE);
	} else if (pid > 0) {
		// Parent process - don't wait for child to complete
		return true;
	} else {
		// Fork failed
		return false;
	}
}

int main() {
	cout << "RJE Server starting..." << endl;
//load user database from file
	if (!load_user_db()) {
		cerr << "Failed to load user database. Exiting." << endl;
		return 1;
	}

	cout << "User database loaded with " << users.size() << " users." << endl; //print number of users loaded

	while (true) {
		cout << "Waiting for client connection..." << endl;

		// Create named pipe if it doesn't exist
		if (mkfifo(myfifo, 0666) == -1) {
			if (errno != EEXIST) {
				perror("mkfifo");
				return 1;
			}
		}

		// Parse client command
		COMMAND request = parseCmd();
//if no command was read, remove named pipe
		if (request.empty()) {
			unlink(myfifo);
			continue;    //go back and wait for next client
		}

		// Handle USER command
		if (request[0] == "USER" && request.size() >= 3) { //username and hash
			string username = request[1]; //extract username
			string password_hash = request[2]; //extract hash

			if (authenticate_user(username, password_hash)) { //check username and password
				Respond("+ACCOUNT VALID"); // account valid
				cout << "User " << username << " authenticated successfully." << endl;

				// Wait for EXEC command
				COMMAND exec_cmd = parseCmd();

				if (!exec_cmd.empty() && exec_cmd[0] == "EXEC") { //exec program and argument
					pid_t pid;
					if (execute_command(exec_cmd, pid)) {
						string response = "+EXEC SUCCESSFUL PID " + to_string(pid);
						Respond(response); //send response to client
						cout << "Executed command with PID: " << pid << endl;
					} else {
						Respond("-EXEC FAILED"); //else it failed
						cout << "Failed to execute command." << endl;
					}
				} else {
					Respond("-INVALID COMMAND"); //invalid command received
				}
			} else { //auth failed
				Respond("-INVALID ACCOUNT."); 
				Respond("+GOODBYE");
				cout << "Authentication failed for user: " << username << endl;
			}
		} else {
			Respond("-INVALID REQUEST");   //command is not user
		}

		// Clean up named pipe for the next client
		unlink(myfifo);
	}

	return 0;
}