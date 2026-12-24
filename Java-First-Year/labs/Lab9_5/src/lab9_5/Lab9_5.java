package lab9_5;

/**
 *
 * @author Stephen Omitoki
 */
/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab9_5 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int rows;
        boolean yes = true;
        String user;
        while (yes = true) {
            System.out.println("Example Run : ");
            System.out.println();
            System.out.println("Pattern Shapes Program (PSP)");
            System.out.print("How many rows in your pyramid ( 3 - 9) : ");
            rows = input.nextInt();

            for (int i = 0; i < rows; i++) {
                for (int j = i; j < rows; j++) {
                    System.out.print(" ");
                }
                for (int k = 0; k <= i * 2; k++) {
                    System.out.print("*");
                }
                System.out.println();
            }

            System.out.println();
            System.out.println();
            System.out.print("Do you wish to do another (Y/N)? : ");
            user = input.next().toUpperCase();
            if (user.equals("Y")) {
                yes = true;
            }
            if (user.equals("N")) {
                yes = false;

                System.out.println("Thank you for using PSP");
                break;

// TODO code application logic here
            }

        }

    }
}
