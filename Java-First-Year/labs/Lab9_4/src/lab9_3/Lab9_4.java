/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab9_3;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab9_4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int EnterPattern = 4;
        int sum = 0;
        int row = 7;
        String loop = "Y";

        while (loop.equals("Y")) {
            System.out.println("Example Run : ");
            System.out.println();
            System.out.println("Pattern Generator Program (PGP)");

            do {
                System.out.print("Choose a pattern (1 - 4) : ");
                EnterPattern = input.nextInt();
                System.out.println();

                if (!(EnterPattern >= 1 && EnterPattern <= 4)) {
                    System.out.println("Incorrect - Must be between 1 - 4");
                }
            } while (!(EnterPattern >= 1 && EnterPattern <= 4));

            do {
                System.out.print("How many rows (3 - 9)  : ");
                row = input.nextInt();

                if (row >= 3 && row <= 9) {
                } else {
                    System.out.println("Incorrect - Must be between 3 - 9");

                }
            } while (!(row >= 3 && row <= 9));

            if (EnterPattern == 1) {
                for (int i = 1; i <= row; i++) {
                    for (int j = 1; j <= i; j++) {
                        System.out.printf(" %1d ", j);
                    }
                    System.out.println();
                }
            }
            System.out.println();

            if (EnterPattern == 2) {
                for (int a = row; a >= 1; a--) {
                    for (int b = 1; b <= a; b++) {
                        System.out.printf(" %1d ", b);
                    }
                    System.out.println();
                }
            }
            System.out.println();

            if (EnterPattern == 3) {
                for (int c = 1; c <= row; c++) {
                    for (int d = 1; d <= row - c; d++) {
                        System.out.print("  ");
                    }
                    for (int e = c; e > 0; e--) {
                        System.out.printf(" %1d ", e);
                    }
                    System.out.println();
                }
            }
            System.out.println();

            if (EnterPattern == 4) {
                for (int n = 0; n < row; n++) {
                    for (int m = row; m >= row - n; m--) {
                        System.out.print("  ");
                    }
                    for (int p = 1; p <= row - n; p++) {
                        System.out.printf(" %1d ", p);
                    }
                    System.out.println();

                }

            }

            System.out.println();
            System.out.println();
            System.out.print("Do you wish to do another (Y/N)? : ");
            loop = input.next().toUpperCase();
            System.out.println("Thank you for using PGP");

// TODO code application logic here
        }

    }

}
