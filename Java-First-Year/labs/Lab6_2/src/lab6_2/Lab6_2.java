/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab6_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab6_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        System.out.println("Arithmetic Practice Program");
        System.out.println();

        int answer = 0;
        int reply;
        int operation;

        String operandDisplay = "";

        int random1 = (int) (Math.random() * 20) + 1;
        int random2 = (int) (Math.random() * 20) + 1;
        operation = (int) (Math.random() * 5);

        if (operation == 0) {
            operandDisplay = " + ";
            answer = random1 + random2;
        } else if (operation == 1) {
            operandDisplay = " - ";
            answer = random1 - random2;

        } else if (operation == 2) {
            operandDisplay = " * ";
            answer = random1 * random2;
        } else if (operation == 3) {
            operandDisplay = " / ";
            answer = random1 / random2;
        } else if (operation == 4) {
            operandDisplay = " % ";
            answer = random1 % random2;

        }
        System.out.print("Question : " + random1 + operandDisplay + random2 + " =");
        reply = input.nextInt();

        if (reply == answer) {
            System.out.println("Correct");
        } else {
            System.out.println("Incorrect");
        }

// TODO code application logic here
    }

}
