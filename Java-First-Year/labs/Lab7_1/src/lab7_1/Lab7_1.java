/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab7_1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab7_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int num, a, a_mod, b, b_mod, c, d;

        System.out.print("Enter a four digit integer : ");
        num = input.nextInt();
        a = num / 1000;
        a_mod = num % 1000;
        b = a_mod / 100;
        b_mod = a_mod % 100;
        c = b_mod / 10;
        d = b_mod % 10;

        System.out.println();

        if (a != d) {
            System.out.println(num + " is NOT a palindrome");
        } else if (b != c) {
            System.out.println(num + "is NOT a palindrome");
        } else {
            System.out.println(num + " is a palindrome");
        }

    }

}
// TODO code application logic here

