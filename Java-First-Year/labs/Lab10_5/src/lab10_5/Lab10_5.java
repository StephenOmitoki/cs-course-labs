/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab10_5;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab10_5 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        System.out.print("Enter the range of values you wish to test: ");
        int test = input.nextInt();
        int[] generatedNumbers = new int[test + 1];
        int count = 0;
        boolean patternMatched = false;

        while (patternMatched) {
            int randomNumber = (int) (Math.random() * test + 1);
            generatedNumbers[randomNumber] = randomNumber;
            count++;

            System.out.println("Generated number" + count + ":" + randomNumber);

            patternMatched = true;
            for (int i = 0; i <= test; i++) {
                if (generatedNumbers[i] != i) {
                    patternMatched = false;
                    break;
                }
            }

        }

        System.out.println("It took " + count + " draws to pick every value in the range 0 to " + test);
        System.out.println();

        // TODO code application logic here
    }

}
