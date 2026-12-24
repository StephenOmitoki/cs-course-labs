/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab8_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab8_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        System.out.println("Arithmetic Practice Program");
        System.out.println();

        int answer = 0;
        int reply = 0;
        int operation, question;
        int tries = 1;
        String op = "";
        int correct = 0;

        System.out.print("How many questions do you wish to try : ");
        question = input.nextInt();

        while (tries <= question) {
            int random1 = (int) (Math.random() * 100) + 1;
            int random2 = (int) (Math.random() * 100) + 1;
            operation = (int) (Math.random() * 5);

            switch (operation) {
                case 0:
                    op = " + ";
                    answer = random1 + random2;
                    break;
                case 1:
                    op = " - ";
                    answer = random1 - random2;
                    break;
                case 2:
                    op = " * ";
                    answer = random1 * random2;
                    break;
                case 3:
                    op = " / ";
                    answer = random1 / random2;
                    break;
                case 4:
                    op = " % ";
                    answer = random1 % random2;
                    break;
                default:
                    break;

            }
            System.out.print("Question " + tries + ": " + random1 + op + random2 + " = ");
            reply = input.nextInt();

            if (reply == answer) {
                System.out.println("Correct");
                correct++;
            } else {
                System.out.println("Not Correct, the answer is : " + answer);
            }
            tries++;
            System.out.println();
        }
        System.out.println();
        System.out.println("You got " + correct + " correct answers out of " + question + " questions given.");
        System.out.println();

    }
}

// TODO code application logic here

