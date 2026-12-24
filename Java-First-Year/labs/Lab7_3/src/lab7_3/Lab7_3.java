/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab7_3;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab7_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int bottom_left_x, bottom_left_y, top_right_x, top_right_y, point_x, point_y;

        System.out.print("Enter the bottom left X value : ");
        bottom_left_x = input.nextInt();
        System.out.print("Enter the bottom left Y value : ");
        bottom_left_y = input.nextInt();

        System.out.println();

        System.out.print("Enter the top right X value : ");
        top_right_x = input.nextInt();
        System.out.print("Enter the top right Y value : ");
        top_right_y = input.nextInt();

        System.out.println();

        System.out.print("Enter the point X value : ");
        point_x = input.nextInt();
        System.out.print("Enter the point Y value : ");
        point_y = input.nextInt();

        System.out.println();

        if (point_x >= bottom_left_x
                && point_x <= top_right_x
                && point_y >= bottom_left_y
                && point_y <= top_right_y) {
            System.out.println("The point " + "(" + point_x + "," + point_y + ") " + "is contained within the specified rectangle");
        } else {
            System.out.println("The point " + "(" + point_x + "," + point_y + ") " + "is not contained with the rectangle");
        }

        // TODO code application logic here
    }

}
