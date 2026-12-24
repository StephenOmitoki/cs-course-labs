/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package Lab4_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab4_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        double seconds, minutes, hours, days, weeks, remseconds, reminutes, remhours, remdays, remweeks, totalseconds;

        System.out.println(" Reverse Seconds Computation Program");
        System.out.println();

        System.out.println("What is the total number of SECONDS:   ");
        totalseconds = input.nextDouble();
        System.out.println("");

        weeks = (totalseconds / 604800);
        remweeks = (totalseconds % 604800);

        days = (remweeks / 86400);
        remdays = (remweeks % 86400);

        hours = (remdays / 3600);
        remhours = (remdays % 3600);

        minutes = (remhours / 60);
        remseconds = (remhours % 60);

        seconds = (remseconds / 60);

        System.out.println();
        System.out.println("Number of whole WEEKS: " + (int) weeks);

        System.out.println();
        System.out.println("Number of whole DAYS: " + (int) days);

        System.out.println();
        System.out.println("Number of whole HOURS: " + (int) hours);

        System.out.println();
        System.out.println("Number of whole MINUTES: " + (int) minutes);

        System.out.println();
        System.out.println("Number of SECONDS: " + (int) remseconds);

        // TODO code application logic here
    }

}
