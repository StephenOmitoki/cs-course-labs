import java.util.Scanner;
import java.io.File;
import java.io.FileNotFoundException;

public class SimpletronV2 {

    // Memory and Register fields
    private static final int MEMORY_SIZE = 10000;
    private static final int HALT_OPCODE = 45;
    
    private int[] memoryArray;
    private int accumulatorRegister;
    private int instructionCounterRegister;
    private int instructionRegister;
    private int indexRegister;
    
    private int currentOperationCode;
    private int currentOperand;

    // Constructor to initialize memory and registers
    public SimpletronV2() {
        memoryArray = new int[MEMORY_SIZE];
        accumulatorRegister = 0;
        instructionCounterRegister = 0;
        indexRegister = 0;
    }

    // Method to load the SML program
    public void loadProgram() throws FileNotFoundException {
        Scanner input = new Scanner(System.in);
        System.out.println("*** Welcome to Simpletron V2! ***");
        System.out.print("Do you have a file that contains your SML program (Y/N)? ");
        String fileOption = input.nextLine();
        
        if (fileOption.equalsIgnoreCase("Y")) {
            System.out.print("Filename: ");
            String fileName = input.nextLine();
            loadProgramFromFile(fileName);
        } else {
            loadProgramFromUserInput();
        }
    }

    // Load program from file
    private void loadProgramFromFile(String fileName) throws FileNotFoundException {
        Scanner fileScanner = new Scanner(new File(fileName));
        int memoryLocation = 0;
        while (fileScanner.hasNext()) {
            String line = fileScanner.nextLine();
            if (line.equalsIgnoreCase("GO")) break;
            memoryArray[memoryLocation++] = Integer.parseInt(line);
        }
    }

    // Load program from user input
    private void loadProgramFromUserInput() {
        Scanner input = new Scanner(System.in);
        int memoryLocation = 0;
        while (true) {
            System.out.printf("%06d ? ", memoryLocation);
            String userInput = input.nextLine();
            if (userInput.equalsIgnoreCase("GO")) break;
            memoryArray[memoryLocation++] = Integer.parseInt(userInput);
        }
    }

    // Run the SimpletronV2 program
    public void executeProgram() {
        boolean haltExecution = false;

        while (!haltExecution) {
            instructionRegister = memoryArray[instructionCounterRegister++];
            currentOperationCode = instructionRegister / 10000;
            currentOperand = instructionRegister % 10000;

            switch (currentOperationCode) {
                case 10: // READ
                    executeRead(currentOperand);
                    break;
                case 11: // WRITE
                    executeWrite(currentOperand);
                    break;
                case 20: // LOAD
                    executeLoad(currentOperand);
                    break;
                case 21: // LOADIM (Immediate load)
                    executeLoadImmediate(currentOperand);
                    break;
                case 25: // STORE
                    executeStore(currentOperand);
                    break;
                case 30: // ADD
                    executeAdd(currentOperand);
                    break;
                case HALT_OPCODE: // HALT
                    haltExecution = true;
                    executeHalt();
                    break;
                default:
                    System.out.println("Error: Invalid operation code encountered.");
                    haltExecution = true;
                    performCoreDump();
                    break;
            }
        }
    }

    // Methods for SML instructions

    private void executeRead(int memoryLocation) {
        Scanner input = new Scanner(System.in);
        System.out.print("Input a number: ");
        memoryArray[memoryLocation] = input.nextInt();
    }

    private void executeWrite(int memoryLocation) {
        System.out.println("Memory[" + memoryLocation + "] = " + memoryArray[memoryLocation]);
    }

    private void executeLoad(int memoryLocation) {
        accumulatorRegister = memoryArray[memoryLocation];
    }

    private void executeLoadImmediate(int value) {
        accumulatorRegister = value;
    }

    private void executeStore(int memoryLocation) {
        memoryArray[memoryLocation] = accumulatorRegister;
    }

    private void executeAdd(int memoryLocation) {
        accumulatorRegister += memoryArray[memoryLocation];
    }

    private void executeHalt() {
        System.out.println("Program execution has halted.");
        performCoreDump();
    }

    // Core dump method to display registers and memory state
    private void performCoreDump() {
        System.out.println("*** Core Dump ***");
        System.out.println("REGISTERS:");
        System.out.printf("Accumulator: %06d\n", accumulatorRegister);
        System.out.printf("Instruction Counter: %06d\n", instructionCounterRegister);
        System.out.printf("Index Register: %06d\n", indexRegister);
        System.out.printf("Instruction Register: %06d\n", instructionRegister);
        System.out.printf("Operation Code: %02d\n", currentOperationCode);
        System.out.printf("Operand: %04d\n", currentOperand);

        System.out.println("MEMORY:");
        for (int page = 0; page < 100; page++) {
            System.out.printf("PAGE %02d: ", page);
            for (int word = 0; word < 100; word++) {
                System.out.printf("%06d ", memoryArray[page * 100 + word]);
                if (word % 10 == 9) System.out.println();
            }
        }
    }

    // Main method to run the SimpletronV2 simulator
    public static void main(String[] args) throws FileNotFoundException {
        SimpletronV2 simpletron = new SimpletronV2();
        simpletron.loadProgram(); // Load the program
        simpletron.executeProgram(); // Execute the program
    }
}
