/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package speedtest;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class SpeedTest {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        double distance, hours, minutes, totalminutes, seconds, totalseconds, time, speed;

        System.out.println("Bike computer helper");
        System.out.println();

        System.out.print("Enter the number of meters traveled : ");
        distance = input.nextInt();

        System.out.print("Enter the number of hours you took : ");
        hours = input.nextInt();

        System.out.print("Enter the number of minutes traveled : ");
        minutes = input.nextInt();

        System.out.print("Enter the number of seconds traveled : ");
        seconds = input.nextInt();

        totalseconds = hours * 3600;
        totalminutes = minutes * 60;
        time = totalseconds + totalminutes + seconds;
        speed = distance / time;

        System.out.println();
        System.out.println("Your average speed was: " + (int) (speed * 100) / 100.0 + " m/sec");

        // TODO code application logic here
    }

}
