/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab10_4;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab10_4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int values;

        System.out.print("How many values do you wish to compute: ");
        values = input.nextInt();

        int rand[] = new int[values];
        for (int k = 0; k < rand.length; k++);
        {
            int k = 0;
            rand[k] = (int) (Math.random() * 21);
        }
        // System.out.print("Generated Array:");
        //for (int i = 0; i < rand.length; i++) {
        System.out.print("Generated Array:");

        for (int i = 0; i < rand.length; i++) {
            System.out.print(rand[i] + "");
        }
        System.out.println();

        int[] set = new int[values];
        int uniquenum = 0;

        for (int i = 0; i < rand.length; i++) {
            boolean duplicate = false;

            for (int j = 0; j < uniquenum; j++) {
                if (rand[i] == set[j]) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate == false) {
                set[uniquenum] = rand[i];
                uniquenum++;
                if (uniquenum == values) {
                    break;
                }
            }

        }

        System.out.print("Set values:");
        System.out.print("{");
        for (int i = 0; i < uniquenum; i++) {
            System.out.print(set[i] + "");
        }
        System.out.print("}");
        System.out.println();
        System.out.print(uniquenum);
    }
}
