#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <cmath>

using namespace std;

// Define operation codes as constants outside the class
const int READ = 10;
const int WRITE = 11;
const int LOAD = 20;
const int LOADIM = 21;
const int LOADX = 22;
const int STORE = 25;
const int STOREIDX = 26;
const int ADD = 30;
const int ADDX = 31;
const int SUBTRACT = 32;
const int SUBTRACTX = 33;
const int DIVIDE = 34;
const int DIVIDEX = 35;
const int MULTIPLY = 36;
const int MULTIPLYX = 37;
const int INC = 38;
const int DEC = 39;
const int BRANCH = 40;
const int BRANCHNEG = 41;
const int BRANCHZERO = 42;
const int SWAP = 43;
const int HALT = 45;

class SimpletronV2 {
private:
    // Memory: 100 pages of 100 words each (10,000 total)
    int memory[10000] = {0};
    
    // Registers
    int accumulator = 0;
    int instructionCounter = 0;
    int instructionRegister = 0;
    int indexRegister = 0;
    int operationCode = 0;
    int operand = 0;
    
    // Status flags
    bool running = false;
    bool error = false;
    
    void dumpCore(int startPage, int endPage) {
        cout << "\n*** Core Dump ***\n";
        cout << "REGISTERS:\n";
        cout << "accumulator\t\t" << setw(6) << setfill('0') << accumulator << endl;
        cout << "instructionCounter\t" << setw(6) << instructionCounter << endl;
        cout << "indexRegister\t\t" << setw(6) << indexRegister << endl;
        cout << "operationCode\t\t" << setw(2) << operationCode << endl;
        cout << "operand\t\t\t" << setw(4) << operand << endl;
        
        for (int page = startPage; page <= endPage; page++) {
            cout << "\nPAGE # " << setw(2) << setfill('0') << page << endl;
            cout << "MEMORY\n   ";
            
            // Print column headers
            for (int col = 0; col < 10; col++) {
                cout << setw(7) << col << " ";
            }
            cout << endl;
            
            // Print memory contents
            for (int row = 0; row < 10; row++) {
                cout << setw(2) << row * 10 << " ";
                for (int col = 0; col < 10; col++) {
                    int loc = page * 100 + row * 10 + col;
                    cout << (memory[loc] >= 0 ? "+" : "-") 
                         << setw(5) << setfill('0') << abs(memory[loc]) << " ";
                }
                cout << endl;
            }
        }
    }
    
    void handleError(const string& message) {
        error = true;
        cout << "\n*** " << message << " ***\n";
        dumpCore(0, 0);
    }
    
    int readInput() {
        int value;
        cout << "Enter an integer: ";
        cin >> value;
        
        while (cin.fail() || value < -99999 || value > 99999) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a 5-digit signed integer: ";
            cin >> value;
        }
        
        return value;
    }
    
    void writeOutput(int value) {
        cout << "Output: " << value << endl;
    }
    
public:
    void loadProgram() {
        cout << "*** Welcome to Simpletron V2! ***\n";
        cout << "*** Do you have a file that contains your SML program (Y/N)? ";
        
        char choice;
        cin >> choice;
        
        if (toupper(choice) == 'Y') {
            string filename;
            cout << "Filename: ";
            cin >> filename;
            
            ifstream inputFile(filename);
            if (!inputFile) {
                cerr << "Error opening file.\n";
                return;
            }
            
            int location = 0;
            int word;
            while (inputFile >> word && location < 10000) {
                if (word < -999999 || word > 999999) {
                    cerr << "Invalid word at location " << location << ". Must be between -999999 and +999999.\n";
                    return;
                }
                memory[location++] = word;
            }
            cout << "Program loaded successfully.\n";
        } else {
            cout << "*** Please enter your program one instruction (or data word) at a time ***\n";
            cout << "*** Type the word for each location. Enter -999999 to stop entering ***\n";
            
            for (int i = 0; i < 10000; i++) {
                cout << setw(6) << setfill('0') << i << " ? ";
                int word;
                cin >> word;
                
                if (word == -999999) break;
                if (word < -999999 || word > 999999) {
                    cout << "Invalid word. Must be between -999999 and +999999. Try again.\n";
                    i--; // Retry this location
                    continue;
                }
                
                memory[i] = word;
            }
        }
    }
    
    void execute() {
        running = true;
        error = false;
        instructionCounter = 0;
        
        while (running && !error) {
            // Fetch
            instructionRegister = memory[instructionCounter];
            operationCode = instructionRegister / 10000;
            operand = instructionRegister % 10000;
            
            // Execute
            switch (operationCode) {
                case READ:
                    memory[operand] = readInput();
                    instructionCounter++;
                    break;
                    
                case WRITE:
                    writeOutput(memory[operand]);
                    instructionCounter++;
                    break;
                    
                case LOAD:
                    accumulator = memory[operand];
                    instructionCounter++;
                    break;
                    
                case LOADIM:
                    accumulator = operand;
                    instructionCounter++;
                    break;
                    
                case LOADX:
                    indexRegister = memory[operand];
                    instructionCounter++;
                    break;
                    
                case STORE:
                    memory[operand] = accumulator;
                    instructionCounter++;
                    break;
                    
                case STOREIDX:
                    memory[indexRegister] = accumulator;
                    instructionCounter++;
                    break;
                    
                case ADD:
                    accumulator += memory[operand];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case ADDX:
                    accumulator += memory[indexRegister];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case SUBTRACT:
                    accumulator -= memory[operand];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case SUBTRACTX:
                    accumulator -= memory[indexRegister];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case DIVIDE:
                    if (memory[operand] == 0) {
                        handleError("Attempt to divide by zero");
                    } else {
                        accumulator /= memory[operand];
                        instructionCounter++;
                    }
                    break;
                    
                case DIVIDEX:
                    if (memory[indexRegister] == 0) {
                        handleError("Attempt to divide by zero");
                    } else {
                        accumulator /= memory[indexRegister];
                        instructionCounter++;
                    }
                    break;
                    
                case MULTIPLY:
                    accumulator *= memory[operand];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case MULTIPLYX:
                    accumulator *= memory[indexRegister];
                    if (abs(accumulator) > 99999) {
                        handleError("Accumulator overflow");
                    }
                    instructionCounter++;
                    break;
                    
                case INC:
                    indexRegister++;
                    instructionCounter++;
                    break;
                    
                case DEC:
                    indexRegister--;
                    instructionCounter++;
                    break;
                    
                case BRANCH:
                    instructionCounter = operand;
                    break;
                    
                case BRANCHNEG:
                    if (accumulator < 0) {
                        instructionCounter = operand;
                    } else {
                        instructionCounter++;
                    }
                    break;
                    
                case BRANCHZERO:
                    if (accumulator == 0) {
                        instructionCounter = operand;
                    } else {
                        instructionCounter++;
                    }
                    break;
                    
                case SWAP: {
                    int temp = accumulator;
                    accumulator = indexRegister;
                    indexRegister = temp;
                    instructionCounter++;
                    break;
                }
                    
                case HALT:
                    running = false;
                    cout << "\n*** Simpletron execution terminated ***\n";
                    dumpCore(operand / 100, operand % 100);
                    break;
                    
                default:
                    handleError("Invalid operation code");
                    break;
            }
            
            // Prevent infinite loops
            if (instructionCounter >= 10000) {
                handleError("Instruction counter out of bounds");
            }
        }
    }
};

int main() {
    SimpletronV2 computer;
    computer.loadProgram();
    computer.execute();
    return 0;
}