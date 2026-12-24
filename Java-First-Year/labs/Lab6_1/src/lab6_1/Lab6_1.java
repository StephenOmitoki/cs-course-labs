/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab6_1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab6_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int x, y, multiplication, subtraction, addition, division, remainder;
        String tmp;

        System.out.println("Integer Math Calculator Program");
        System.out.println();

        System.out.println("Operations Available");
        System.out.println();

        System.out.println("+ Addition");
        System.out.println("- Subtraction");
        System.out.println("* Multiplication");
        System.out.println("/ Division");
        System.out.println("% Remainder");

        System.out.println();

        System.out.print("Which Operator do you wish  :");
        System.out.println();

        //addition
        tmp = input.next();
        if (tmp.charAt(0) == '+') {
            System.out.print("Enter the Value for X  :");
            x = input.nextInt();
            System.out.print("Enter the Value for Y  :");
            y = input.nextInt();
            addition = x + y;

            System.out.println();
            System.out.printf("%d + %d = %d", x, y, addition);

        } //subtraction
        else if (tmp.charAt(0) == '-') {
            System.out.print("Enter the Value for X  :");
            x = input.nextInt();
            System.out.print("Enter the Value for Y  :");
            y = input.nextInt();
            subtraction = x - y;

            System.out.printf("%d + %d = %d", x, y, subtraction);

        } //multiplication
        else if (tmp.charAt(0) == '*') {
            System.out.print("Enter the Value for X  :");
            x = input.nextInt();
            System.out.print("Enter the Value for Y  :");
            y = input.nextInt();
            multiplication = x * y;

            //System.out.println("x * y = " + multiplication);
            System.out.printf("%d + %d = %d", x, y, multiplication);

        } //division
        else if (tmp.charAt(0) == '/') {
            System.out.print("Enter the Value for X  :");
            x = input.nextInt();
            System.out.print("Enter the Value for Y  :");
            y = input.nextInt();
            division = x / y;

            System.out.printf("%d + %d = %d", x, y, division);

        } //remainder
        else if (tmp.charAt(0) == '%') {
            System.out.print("Enter the Value for X  :");
            x = input.nextInt();
            System.out.print("Enter the Value for Y  :");
            y = input.nextInt();
            remainder = x % y;

            System.out.printf("%d + %d = %d", x, y, remainder);
            System.out.println();

            // TODO code application logic here
        }
    }

}
