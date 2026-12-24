/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab9_1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab9_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int steps = input.nextInt();

        double direction;
        int x = 0;
        int y = 0;
        String tmp = "";

        System.out.println("\nDrunkard walk\n");
        System.out.println("Step\tDirection\t\tLocation");

        for (int i = 1; i <= steps; i++) {
            direction = (int) (Math.random() * 4 + 1);
            if (direction == 0) {
                y++;
                tmp = "NORTH";
            } else if (direction == 1) {
                x++;
                tmp = "EAST";
            } else if (direction == 2) {
                y--;
                tmp = "SOUTH";
            } else if (direction == 3) {
                x--;
                tmp = "WEST";

            }
            System.out.printf("%d\t%s\t\t(%d, %d)\n", i, tmp, x, y);
            // TODO code application logic here
        }

        double distance = Math.sqrt(x * x + y * y);
        System.out.printf("\nDistance to lamp post = %.2f steps\n", distance);
    }

}
