/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab10_1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab10_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int[] array = new int[10];
        for (int k = 0; k < array.length; k++) {
            array[k] = 1 + (int) (Math.random() * 9);
        }

        System.out.println("Array Processing");
        System.out.print("List:");

        for (int i = 0; i <= array.length - 1; i++) {
            System.out.printf("%2d", array[i]);

        }
        System.out.println("");

        for (int j = 1; j < array.length; j++) {
            System.out.print("Gap " + j + " ");
            System.out.printf("%5d", (array[j] - array[j - 1]));
            System.out.println("");
        }

    }

}
