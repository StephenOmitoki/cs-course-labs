/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab9_22;

import java.io.File;
import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab9_22 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {

        Scanner input = new Scanner(System.in);
        String Answers, Answerkey;
        int i = 0, correct = 0;
        int score = 0;
        System.out.print("Enter the Answer key : ");
        Answerkey = input.next();
        System.out.print("Enter the Quiz answers : ");
        Answers = input.next();

        while (i < Answerkey.length()) {
            if (Answerkey.charAt(i) == Answers.charAt(i)) {
                correct++;
            }
            i++;
        }
        System.out.println("Quiz Score : " + correct + " out of " + Answerkey.length() + " correct");
        // TODO code application logic here
    }

}
