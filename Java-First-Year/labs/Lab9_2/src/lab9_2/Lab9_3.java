/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab9_2;

import java.io.File;
import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab9_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {

        Scanner inputFile = new Scanner(new File("QuizData.txt"));

        int max, total = 1, tot = 0, aa;
        double avg;
        char a, b;
        int length;

        String quiz, key, name, answer;
        quiz = inputFile.nextLine();
        max = inputFile.nextInt();
        inputFile.nextLine();
        key = inputFile.nextLine().toUpperCase();
        length = key.length();

        System.out.println(quiz);

        while (total <= max) {
            answer = inputFile.next().toUpperCase().substring(0, length);

            name = inputFile.nextLine();
            int i = 0;
            int count = 0;

            while (i < length) {
                a = key.charAt(i);
                b = answer.charAt(i);
                if (a == b) {
                    count++;
                }
                i++;
            }
            aa = count;
            tot = tot + aa;
            total++;
            System.out.printf("%1d    : %5s \n", count, name);
        }
        avg = (double) tot / max;
        System.out.println();
        System.out.printf("Class Average = %4.2f \n", avg);

        // TODO code application logic here
    }

}
