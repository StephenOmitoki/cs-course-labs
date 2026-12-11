package com.mycompany.simpletronv2;

import java.util.Scanner;

public class SimpletronV2 {

    private final int[] memory;
    private int accumulator;
    private int instructionCounter;
    private int instructionRegister;
    private int indexRegister;
    private boolean isRunning; // Control for the main loop
    private final Scanner scanner;

    // Constants for operation codes
    public static final int READ = 10;
    public static final int WRITE = 11;
    public static final int LOAD = 20;
    public static final int LOADIM = 21;
    public static final int LOADX = 22;
    public static final int STORE = 25;
    public static final int STOREIDX = 26;
    public static final int ADD = 30;
    public static final int ADDX = 31;
    public static final int SUBTRACT = 32;
    public static final int SUBTRACTX = 33;
    public static final int DIVIDE = 34;
    public static final int DIVIDEX = 35;
    public static final int MULTIPLY = 36;
    public static final int MULTIPLYX = 37;
    public static final int INC = 38;
    public static final int DEC = 39;
    public static final int BRANCH = 40;
    public static final int BRANCHNEG = 41;
    public static final int BRANCHZERO = 42;
    public static final int SWAP = 43;
    public static final int HALT = 45;

    public SimpletronV2() {
        memory = new int[10000];
        accumulator = 0;
        instructionCounter = 0;
        instructionRegister = 0;
        indexRegister = 0;
        isRunning = true; // Program is running by default
        scanner = new Scanner(System.in);
    }

    public void execute() {
        while (isRunning) {
            // Fetch instruction
            instructionRegister = memory[instructionCounter];
            instructionCounter++;

            // Decode instruction
            int operation = instructionRegister / 100; // Assume first two digits are the operation code
            int operand = instructionRegister % 100;  // Last two digits are the memory location or immediate value

            // Execute instruction
            executeInstruction(operation, operand);
        }
    }

    private void executeInstruction(int operation, int operand) {
        switch (operation) {
            case READ:
                System.out.println("Enter an integer:");
                memory[operand] = scanner.nextInt();
                break;

            case WRITE:
                System.out.println("Output: " + memory[operand]);
                break;

            case LOAD:
                accumulator = memory[operand];
                break;

            case LOADIM:
                accumulator = operand;
                break;

            case LOADX:
                indexRegister = memory[operand];
                break;

            case STORE:
                memory[operand] = accumulator;
                break;

            case STOREIDX:
                memory[indexRegister] = accumulator;
                break;

            case ADDX:
                accumulator += memory[indexRegister];
                break;

            case SUBTRACT:
                accumulator -= memory[operand];
                break;

            case DIVIDE:
                accumulator /= memory[operand];
                break;

            case DIVIDEX:
                accumulator /= memory[indexRegister];
                break;

            case MULTIPLY:
                accumulator *= memory[operand];
                break;

            case MULTIPLYX:
                accumulator *= memory[indexRegister];
                break;

            case INC:
                indexRegister++;
                break;

            case DEC:
                indexRegister--;
                break;

            case BRANCH:
                instructionCounter = operand;
                break;

            case BRANCHNEG:
                if (accumulator < 0) {
                    instructionCounter = operand;
                }
                break;

            case BRANCHZERO:
                if (accumulator == 0) {
                    instructionCounter = operand;
                }
                break;

            case SWAP:
                int temp = accumulator;
                accumulator = indexRegister;
                indexRegister = temp;
                break;

            case HALT:
                System.out.println("Program halted.");
                isRunning = false;
                dumpCore();
                break;

            default:
                System.out.println("Unknown operation code: " + operation);
                isRunning = false;
                break;
        }
    }

    private void dumpCore() {
        System.out.println("PAGE # 00");
        System.out.println("REGISTERS:");
        System.out.printf("Accumulator: %06d\n", accumulator);
        System.out.printf("InstructionCounter: %06d\n", instructionCounter);
        System.out.printf("IndexRegister: %06d\n", indexRegister);
        System.out.printf("InstructionRegister: %06d\n", instructionRegister);

        System.out.println("MEMORY:");
        for (int i = 0; i < 10; i++) {
            System.out.printf("%06d ", memory[i]);
        }
        System.out.println();
    }

    public static void main(String[] args) {
        SimpletronV2 Simpletron = new SimpletronV2();

    }
}
