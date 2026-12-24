/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab8_1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab8_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int num;
        double x;

        System.out.println("Harmonic Numbers");
        System.out.print("Enter the harmonic number that you wish to computed: ");
        System.out.println();

        num = input.nextInt();
        double k = 1;

        double sum = 0;
        while (k <= num) {
            x = (1 / k);
            sum += x;
            k++;

            //System.out.println("k = " + (int) (k - 1) + " term = " + x + " Harmonic value = " + sum);
            //System.out.printf("%2d       %2.6f \n", count, prob);
            System.out.printf("k =" + "%d" + "    term = " + "%7.5f" + "   Harmonic value = " + "%7.5f\n", (int) k, x, sum);

        }

        // TODO code application logic here
    }

}
