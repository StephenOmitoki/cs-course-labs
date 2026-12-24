/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab8_4;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab8_4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int a, b, c;
        int count = 0;
        int total = 0;
        int throwValue = 0;

        while (count < 10000) {
            a = (int) (Math.random() * 6) + 1;
            b = (int) (Math.random() * 6) + 1;
            c = (int) (Math.random() * 6) + 1;

            if ((a == b) && (a == c)) {

                if (a == 6) {
                    throwValue = 20;
                } else {
                    throwValue = 10;
                }

            } else if ((a == b) || (a == c) || (b == c)) {

                throwValue = 5;
            } else {

                throwValue = -1;
            }
            total += throwValue;
            count++;
        }

        System.out.println("Casino Dice throw simulation");
        System.out.println();
        System.out.println("After 10,000 runs the player made $" + total);
        System.out.println("This is a bad game for the casino");
        // TODO code application logic here
    }

}
