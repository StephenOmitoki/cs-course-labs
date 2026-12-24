/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/**
 *
 * @author Stephen Omitoki
 */
import java.util.Scanner;

public class Lab5_3 {

    public static void main(String args[]) {
        //creates a Scanner object to obtain input from console window
        Scanner input = new Scanner(System.in);

        int n;
        int digit;
        int firstnum;
        int num1;
        int num2;
        int num3;
        int num4;
        int num5;
        int sum;

        System.out.println("Integer Math Calculator Program");
        System.out.println();

        System.out.println("Operation Available");
        System.out.println();

        System.out.println("+     Addition");
        System.out.println("-     Subtraction");
        System.out.println("*     Multiplication");
        System.out.println("/     Division");
        System.out.println("%     Remainder");

        //get input data from the user
        System.out.print("Which operation do you wish         : ");
        weeks = input.nextInt();
        System.out.println();

        System.out.print("How many WEEKS    :   "); //prompt user for an action
        weeks = input.nextInt();
        System.out.print("How many WEEKS    :   ");
        weeks = input.nextInt();

//prompt user for an action
        digit = input.nextInt();                         //read what the user enters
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

        //print out the results of some simple computations
        System.out.println();
        System.out.println("The sum of the digits in  " + firstnum + " is    : " + sum);

    }   // end method main  

}
