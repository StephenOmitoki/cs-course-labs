/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package funnums;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class FunNums {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int n, num1, num2, num3, sum;

        System.out.println("Fun with numbers");
        System.out.println();

        System.out.println("Enter a single digit number : ");
        n = input.nextInt();
        num1 = n * 11;
        num2 = n * 111;
        num3 = n * 1111;

        sum = n + num1 + num2 + num3;

        System.out.println();
        System.out.println("The sum of the sequence is: " + sum);

        // TODO code application logic here
    }

}
