/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */

/**
 *
 * @author Stephen Omitoki
 */

/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
/**
 *
 * @author Stephen Omitoki
 */
import java.util.Scanner;

public class Lab5_1 {

    public static void main(String args[]) {
        //creates a Scanner object to obtain input from console window
        Scanner input = new Scanner(System.in);

        double lat1, long1, lat2, long2, lat1_rad, long1_rad, lat2_rad, long2_rad, x1, z1, x2, z2, x3, a, distance;
        final double RADIUS = 6391.2;

        System.out.println("Great Circle Distance Program");
        System.out.println();

        //get input data from the user
        System.out.println("Start Location");

        System.out.print("Enter latitude      :   "); //prompt user for an action
        lat1 = input.nextDouble();                         //read what the user enters

        System.out.print("Enter Longitude     :   "); //prompt user for an action
        long1 = input.nextDouble();
        System.out.println();

        //read what the user enters
        System.out.println("End Location");

        System.out.print("Enter latitude      :   "); //prompt user for an action
        lat2 = input.nextDouble();                       //read what the user enters

        System.out.print("Enter Longitude     :   "); //prompt user for an action
        long2 = input.nextDouble();                      //read what the user enters

        lat1_rad = Math.toRadians(lat1);
        long1_rad = Math.toRadians(long1);

        lat2_rad = Math.toRadians(lat2);
        long2_rad = Math.toRadians(long2);

        x1 = Math.sin(lat1_rad);
        z1 = Math.cos(lat1_rad);

        x2 = Math.sin(lat2_rad);
        z2 = Math.cos(lat2_rad);

        x3 = Math.cos(long2_rad - long1_rad);

        a = (x1 * x2) + (z1 * z2 * x3);

        distance = RADIUS * Math.acos(a);

        System.out.println();
        System.out.println("Computed Distance   :   " + (int)(0.5 + distance) + "Km"); //prompt user for an action
        //read what the user enters

    }
}   // end method main  

