/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package simple.arithmetic;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class SimpleArithmetic {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int x, y;
        int sum, difference, product, remainder, mod;

        System.out.println("Simple arithmetic");
        System.out.println();

        System.out.print("Enter a number for the variable x: ");
        x = input.nextInt();

        System.out.print("Enter a number for the variable y: ");
        y = input.nextInt();

        sum = x + y;
        difference = x - y;
        product = x * y;
        remainder = x / y;
        mod = x % y;

        System.out.println();
        System.out.println("x + y = " + sum);
        System.out.println("x - y = " + difference);
        System.out.println("x * y = " + product);
        System.out.println("x / y = " + remainder);
        System.out.println("x % y = " + mod);

        // TODO code application logic here
    }

}
