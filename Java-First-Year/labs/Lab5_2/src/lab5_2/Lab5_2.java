/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab5_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab5_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        String originalnum;
        int num, rnum, a, b, c, d, e, f, g, sum, difference, rdifference, result;

        System.out.println("Math Magic Trick");
        System.out.println();

        System.out.println("Abracadabra hocus pocus, I predict that the last step will result in the number 1089.");
        System.out.println();

        System.out.println("Enter a 3-digit number in which all digits are decreasing :");
        originalnum = input.next();
        a = (int) originalnum.charAt(0) - 48;
        b = (int) originalnum.charAt(1) - 48;
        c = (int) originalnum.charAt(2) - 48;

        num = (a * 100) + (b * 10) + c;
        rnum = (c * 100) + (b * 10) + a;
        difference = num - rnum;

        d = difference / 100;
        e = difference % 100;
        f = e / 10;
        g = e % 10;

// TODO code application logic here
        //System.out.println(a);
        //System.out.println(b);
        //System.out.println(c);
        //System.out.println(num);
        System.out.println();

        System.out.println("Your number reversed is :" + rnum);
        System.out.println("The difference is :" + difference);
        //System.out.println(d);

        //System.out.println(f);
        //System.out.println(g);
        rdifference = (g * 100) + (f * 10) + d;

        System.out.println();
        System.out.println("The diffeence reversed is: " + rdifference);

        sum = difference + rdifference;

        System.out.println();
        System.out.println("The sum of the two differences is MAGICALLY: " + sum);

    }

}
