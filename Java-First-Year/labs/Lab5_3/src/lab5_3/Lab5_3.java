/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab5_3;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab5_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        double lat1, lat2, long1, long2, lat1_rad, lat2_rad, long1_rad, long2_rad, x1, x2, x3, z1, z2, a;
        double radius = 6391.2;

        System.out.println("Great Circle Distance Program");
        System.out.println("Start Location");
        System.out.print("Enter Latitude: ");

        lat1 = input.nextDouble();

        System.out.print("Enter Longitude: ");
        long1 = input.nextDouble();

        System.out.println("");

        System.out.println("End Location");
        System.out.println("");
        
        System.out.print("Enter Latitude: ");

        lat2 = input.nextDouble();

        System.out.print("Enter Longitude: ");
        long2 = input.nextDouble();

        System.out.println("");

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

        double distance = radius * Math.acos(a);

        System.out.println("Computed Distance :" + (int) distance + "km");

        // TODO code application logic here
    }

}
