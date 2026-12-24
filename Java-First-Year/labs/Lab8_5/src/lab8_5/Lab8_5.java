/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab8_5;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab8_5 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("Lab8Data.txt"));

        int count = 0;
        int order = 1;
        int firstnumber;
        int number;
        int negativenum = 0;
        int positivenum = 0;
        int sumNegative = 0;
        int sumPositive = 0;
        int MAX = Integer.MIN_VALUE;
        int MIN = Integer.MAX_VALUE;

        firstnumber = inputFile.nextInt();

        while (count < firstnumber) {
            number = inputFile.nextInt();
            System.out.printf("Number %2d : %5d \n", order, number);
            if (number < 0) {
                sumNegative += number;
                negativenum++;
                MIN = Math.min(MIN, number);
            } else {
                sumPositive += number;
                positivenum++;
                MAX = Math.max(MAX, number);

            }
            order++;
            count++;

        }

        System.out.println();
        System.out.println("Statistics for Positive values");
        System.out.printf("Count of positive numbers      :%5d \n", positivenum);
        System.out.printf("Sum of positive numbers        :%5d \n", sumPositive);
        System.out.println();

        System.out.println();
        System.out.println("Statistics for Negative values");
        System.out.printf("Count of negative numbers      :%5d \n", negativenum);
        System.out.printf("Sum of negative numbers        :%5d \n", sumNegative);
        System.out.println();

        System.out.println("Overall Stats");

        System.out.printf("Maximum number                 :%5d \n", MAX);
        System.out.printf("Minimum number                 :%5d \n", MIN);
        System.out.println();

        // TODO code application logic here
    }

}
