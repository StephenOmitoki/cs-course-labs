#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <cstdio>

class Simpletron {
public:
	const int pagesize = 100;
	int memory[10000]; //10,000 memory locations
	int accumulator; //arithmetic register
	int instructionCounter; //program counter(holds the next instruction to be executed)
	int indexRegister; //for string and pointer (memory) addressing
	int instructionRegister; //holds the current instruction to be executed


	Simpletron() {
		for (int i = 0; i < 10000; i++) memory[i] = 0;
		accumulator = 0;
		instructionCounter = 0;
		indexRegister = 0;
		instructionRegister = 0;
	}

	void execute() {
		bool running = true;
		while(running) {
			if (instructionCounter < 0 || instructionCounter >= 10000) {
				std::cout << "Error: Instruction Counter is out of bounds. Halting." << std::endl;
				break;
			}
			instructionRegister = memory[instructionCounter];
			int opCode = getopCode(instructionRegister);
			int operand = getOperand(instructionRegister);
			instructionCounter++;
			running = run(opCode, operand);
		}
	}


	void checkOverflow() {
		if (accumulator >= 999999 || accumulator <= -999999 ) {
			std::cout << "Error: Accumulator overflow!" << std::endl;
			HALT();
		}
	}


	int getopCode(int instruction) {
		return abs(instruction / 10000);
	}

	int getOperand(int instruction) {
		return instruction % 10000;
	}



	void READ(int operand) {
		int value;

		while (true) {
			std::cout << "Enter a word: ";

			if (std::cin >> value) {
				if (value == -1) {
					HALT();
					return;
				}
				memory[operand] = value;
				break;
			} else {
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				std::cout << "Please enter a valid integer or -1 to quit.\n";
			}
		}
	}


	void WRITE(int operand) {
		std::cout << "Memory [" << operand << "] = " << memory[operand] << std::endl;
	}

	void LOAD(int operand) {
		accumulator = memory[operand];
	}
	void LOADIM(int operand) {
		accumulator = operand;
	}
	void LOADX(int operand) {
		indexRegister = memory[operand];
	}
	void LOADIDX() {
		accumulator = memory[indexRegister];
	}
	void STORE(int operand) {
		memory[operand] = accumulator;
	}
	void STOREIDX() {
		memory[indexRegister] = accumulator;
	}
	void ADD(int operand) {
		accumulator += memory[operand];
		checkOverflow();
	}
	void ADDX() {
		accumulator += memory[indexRegister];
		checkOverflow();
	}
	void SUBTRACT(int operand) {
		accumulator -= memory[operand];
		checkOverflow();
	}
	void SUBTRACTX() {
		accumulator -= memory[indexRegister];
		checkOverflow();
	}
	void MULTIPLY(int operand) {
		accumulator *= memory[operand];
		checkOverflow();
	}
	void MULTIPLYX() {
		accumulator *= memory[indexRegister];
		checkOverflow();
	}
	void DIVIDE(int operand) {
		if (memory[operand] != 0) accumulator /= memory[operand];
		else {
			std::cout << "Error: Division by zero!" << std::endl;
			HALT();
		}
		checkOverflow();
	}
	void DIVIDEX() {
		if (memory[indexRegister] != 0) accumulator /= memory[indexRegister];
		else {
			std::cout << "Error: Division by zero!" << std::endl;
			HALT();
		}
		checkOverflow();
	}
	void INC() {
		indexRegister++;
	}
	void DEC() {
		indexRegister--;
	}
	void BRANCH(int operand) {
		instructionCounter = operand;
	}
	void BRANCHNEG(int operand) {
		if (accumulator < 0) instructionCounter = operand;
	}
	void BRANCHZERO(int operand) {
		if (accumulator == 0) instructionCounter = operand;
	}
	void SWAP() {
		int temp = accumulator;
		accumulator = indexRegister;
		indexRegister = temp;
	}
	void HALT() {
		std::cout << "Simpletron halted!" << std::endl;
		dumpCore();
	}

	bool run(int opcode, int operand) {
		if (opcode == 10) READ(operand);
		else if (opcode == 11) WRITE(operand);
		else if (opcode == 20) LOAD(operand);
		else if (opcode == 21) LOADIM(operand);
		else if (opcode == 22) LOADX(operand);
		else if (opcode == 23) LOADIDX();
		else if (opcode == 25) STORE(operand);
		else if (opcode == 26) STOREIDX();
		else if (opcode == 30) ADD(operand);
		else if (opcode == 31) ADDX();
		else if (opcode == 32) SUBTRACT(operand);
		else if (opcode == 33) SUBTRACTX();
		else if (opcode == 34) DIVIDE(operand);
		else if (opcode == 35) DIVIDEX();
		else if (opcode == 36) MULTIPLY(operand);
		else if (opcode == 37) MULTIPLYX();
		else if (opcode == 38) INC();
		else if (opcode == 39) DEC();
		else if (opcode == 40) BRANCH(operand);
		else if (opcode == 41) BRANCHNEG(operand);
		else if (opcode == 42) BRANCHZERO(operand);
		else if (opcode == 43) SWAP();
		else if (opcode == 45) {
			HALT();
			return false;
		}
		else {
			std::cout << "Invalid Opcode: " << opcode << std::endl;
			return false;
		}
		return true;
	}


	void dumpCore() {
		int numPages;
		std::cout << "Enter the number of pages to dump: "; //Ask user for number of pages to dump
		std::cin >> numPages;
		for (int page = 0; page < numPages; page++) {
			int startAddress = page * pagesize;
			printf("\nPAGE # %02d\n\n", page);
			printf("REGISTERS:\n\n");
			printf("accumulator          %06d\n", accumulator);
			printf("InstructionCounter   %06d\n", instructionCounter);
			printf("IndexRegister        %06d\n", indexRegister);
			printf("operationCode        %02d\n", instructionRegister / 10000);
			printf("operand              %04d\n\n", instructionRegister % 10000);
			printf("MEMORY\n\n");
			printf("         0      1      2      3      4      5      6      7      8      9\n");
			for (int i = startAddress; i < startAddress + pagesize; i += 10) {
				printf("%2d ", i);
				for (int j = 0; j < 10; j++) printf("%06d ", memory[i + j]);
				printf("\n");
			}
		}
	}
};

int main() {
	Simpletron s;
	std::string user;
	std::cout << "*** Welcome to Simpletron V2! ***" << std::endl;
	do {
		std::cout << "*** Do you have a file that contains your SML program (Y/N)? : ";
		std::cin >> user;
		if (user == "y" || user == "Y") {
			std::cout << "Please enter the name of the file you would like to run in SML: ";
			std::string filePath;
			std::cin >> filePath;
			std::ifstream inputFile(filePath);
			if (!inputFile) std::cout << "Error, file not found: " << filePath << std::endl;
			else {
				int line, i = 0;
				while (inputFile >> line) {
					s.memory[i] = line;
					i++;
				}
				inputFile.close();
				s.instructionCounter = 0;
				s.execute();

			}
		}
		else if (user == "n" || user == "N") {
			s.HALT();

		}
		else std::cout << "Invalid input. Please enter Y or N." << std::endl;
	} while (!(user == "n" || user == "N"));
	return 0;
}