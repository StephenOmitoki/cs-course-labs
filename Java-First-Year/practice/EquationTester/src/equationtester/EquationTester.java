/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package equationtester;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class EquationTester {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int a, b, c, first, second, third, total;
        System.out.println("Equation Tester");
        System.out.println();

        System.out.print("Enter the value for the variable a: ");
        a = input.nextInt();

        System.out.print("Enter the value for the variable b: ");
        b = input.nextInt();

        System.out.print("Enter the value for the variable c: ");
        c = input.nextInt();

        first = ((4 * a) - 2) / (a * (b + 1));
        second = (4 * b) * ((a * c) - b);
        third = ((2 * a) + 3 - b) / (b + c);
        total = first + second - third;

        System.out.println();
        System.out.println("The value of the expression is : " + total);

        // TODO code application logic here
    }

}
