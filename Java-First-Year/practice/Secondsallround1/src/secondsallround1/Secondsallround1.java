/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package secondsallround1;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Secondsallround1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        double weeks, days, hours, minutes, seconds, totalseconds, totalminutes, totalhours, totaldays, totalweeks;

        System.out.println("Seconds Computation Program");
        System.out.println();

        System.out.println("How many WEEKS       :   ");
        weeks = input.nextInt();

        System.out.println("How many DAYS       :   ");
        days = input.nextInt();

        System.out.println("How many HOURS       :   ");
        hours = input.nextInt();

        System.out.println("How many MINUTES      :   ");
        minutes = input.nextInt();

        System.out.println("How many SECONDS      :   ");
        seconds = input.nextInt();

        totalweeks = weeks * 604800;
        totaldays = days * 86400;
        totalhours = hours * 3600;
        totalminutes = minutes * 60;
        totalseconds = totalminutes + totalhours + totaldays + totalweeks + seconds;

        System.out.println();
        System.out.println("Total SECONDS during that time period is      :   " + (int) totalseconds);

        // TODO code application logic here
    }

}
