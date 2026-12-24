/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hello3;

/**
 *
 * @author Stephen Omitoki
 */
import java.util.Scanner;

public class Hello3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        // TODO code application logic here

        Scanner input = new Scanner(System.in);

        int a;
        int b;
        int sum, difference, product;

        System.out.println("This is Hello3");
        System.out.println("");

        System.out.print("Enter a whole number: ");
        a = input.nextInt();

        System.out.print("Enter another number: ");
        b = input.nextInt();

        System.out.println();
        System.out.println("The first number is : " + a);
        System.out.println("The second number is: " + b);
        System.out.println();

        sum = a + b;
        difference = a - b;
        product = a * b;

        System.out.println("Sum of the two numbers is : " + sum);

        System.out.println("Difference of the two numbers is : " + difference);
        System.out.println("Product of the two numbers is. : " + product);
    }
}
