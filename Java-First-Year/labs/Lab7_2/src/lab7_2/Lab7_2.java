/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab7_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab7_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int numerator, denominator, x, y;

        System.out.print("Enter a numerator : ");
        numerator = input.nextInt();
        System.out.print("Enter a denominator : ");
        denominator = input.nextInt();

        x = numerator / denominator;
        y = numerator % denominator;

        if ((numerator > denominator) && (numerator % denominator == 0)) {
            System.out.println(numerator + " / " + denominator + " is an improper fraction, and it can be reduced to " + numerator / denominator);
        } else if (numerator > denominator) {
            System.out.println(numerator + " / " + denominator + " is an improper fraction, and its mixed fraction is " + x + " + " + y + " /" + denominator + " .");

        } else if (numerator < denominator) {
            System.out.println(numerator + " / " + denominator + " is proper fraction");

        }
    }
}

// TODO code application logic here

