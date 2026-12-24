/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab4_3;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab4_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int digit, firstnum, num1, num2, num3, num4, num5, sum;

        System.out.println("Sum of digits");
        System.out.println();

        System.out.println("Please enter a 5 digit number                 :");
        digit = input.nextInt();
        firstnum = digit;

        num1 = digit / 10000;
        digit = digit - (num1 * 10000);

        num2 = digit / 1000;
        digit = digit - (num2 * 1000);

        num3 = digit / 100;
        digit = digit - (num3 * 100);

        num4 = digit / 10;
        digit = digit - (num4 * 10);

        num5 = digit / 1;
        digit = digit - (num5 * 1);

        sum = num1 + num2 + num3 + num4 + num5;

        System.out.println();
        System.out.println("The sum of the digits in " + firstnum + " is   : " + sum);

// TODO code application logic here
    }

}
