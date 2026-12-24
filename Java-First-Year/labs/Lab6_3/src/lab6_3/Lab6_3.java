/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package Lab6_3;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab6_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("PaycheckData3.txt"));

        double Hourlywage, Mondayhours, Tuesdayhours, Wednesdayhours, Thursdayhours, Fridayhours, Saturdayhours, Sundayhours, Hoursworked, Mondayearnings, Tuesdayearnings, Wednesdayearnings, Thursdayearnings, Fridayearnings, Saturdayearnings, Sundayearnings, Weekdayearnings, Weekendearnings, TotalSalary;
        double MondayOT = 0, TuesdayOT = 0, WednesdayOT = 0, ThursdayOT = 0, FridayOT = 0, SaturdayOT = 0, SundayOT = 0, WeekdayOT = 0, WeekendOT = 0;
        double MondayOTearnings = 0, TuesdayOTearnings = 0, WednesdayOTearnings = 0, ThursdayOTearnings = 0, FridayOTearnings = 0, SaturdayOTearnings = 0, SundayOTearnings = 0, WeekdayOTearnings = 0, WeekendOTearnings = 0;

        int EmployeeNumber;
        String FirstName, LastName;

        System.out.println("Employee Paystub");
        System.out.println();

        FirstName = inputFile.next();
        System.out.println("Employee First Name     : " + FirstName);

        LastName = inputFile.next();
        System.out.println("Employee First Name     : " + LastName);

        EmployeeNumber = inputFile.nextInt();
        System.out.println("Employee Number         : " + EmployeeNumber);
        inputFile.nextLine();

        Hourlywage = inputFile.nextDouble();

        Mondayhours = inputFile.nextDouble();

        Tuesdayhours = inputFile.nextDouble();

        Wednesdayhours = inputFile.nextDouble();

        Thursdayhours = inputFile.nextDouble();

        Fridayhours = inputFile.nextDouble();

        Saturdayhours = inputFile.nextDouble();

        Sundayhours = inputFile.nextDouble();

        Hoursworked = Mondayhours + Tuesdayhours + Wednesdayhours + Thursdayhours + Fridayhours + Saturdayhours + Sundayhours;

        /*Mondayearnings = Hourlywage * Mondayhours;
        Tuesdayearnings = Hourlywage * Tuesdayhours;
        Wednesdayearnings = Hourlywage * Wednesdayhours;
        Thursdayearnings = Hourlywage * Thursdayhours;
        Fridayearnings = Hourlywage * Fridayhours;
        Saturdayearnings = Hourlywage * Saturdayhours;
        Sundayearnings = Hourlywage * Sundayhours;

        Weekdayearnings = Mondayearnings + Tuesdayearnings + Wednesdayearnings + Thursdayearnings + Fridayearnings;
        Weekendearnings = Saturdayearnings + Sundayearnings;
        TotalSalary = Weekdayearnings + Weekendearnings;
         */
        if (Mondayhours <= 8) {
            Mondayearnings = Mondayhours * Hourlywage;
        } else {
            Mondayearnings = (8 * Hourlywage);
            MondayOT = Mondayhours - 8;
            MondayOTearnings = (Mondayhours - 8) * (Hourlywage * 1.5);
        }

        if (Tuesdayhours <= 8) {
            Tuesdayearnings = Tuesdayhours * Hourlywage;
        } else {
            Tuesdayearnings = (8 * Hourlywage);
            TuesdayOT = Tuesdayhours - 8;
            TuesdayOTearnings = (Tuesdayhours - 8) * (Hourlywage * 1.5);
        }

        if (Wednesdayhours <= 8) {
            Wednesdayearnings = Wednesdayhours * Hourlywage;
        } else {
            Wednesdayearnings = (8 * Hourlywage);
            WednesdayOT = Wednesdayhours - 8;
            WednesdayOTearnings = (Wednesdayhours - 8) * (Hourlywage * 1.5);
        }

        if (Thursdayhours <= 8) {
            Thursdayearnings = Thursdayhours * Hourlywage;
        } else {
            Thursdayearnings = (8 * Hourlywage);
            ThursdayOT = Thursdayhours - 8;
            ThursdayOTearnings = (Thursdayhours - 8) * (Hourlywage * 1.5);
        }
        if (Fridayhours <= 8) {
            Fridayearnings = Fridayhours * Hourlywage;
        } else {
            Fridayearnings = (8 * Hourlywage);
            FridayOT = Fridayhours - 8;
            FridayOTearnings = (Fridayhours - 8) * (Hourlywage * 1.5);
        }

        if (Saturdayhours <= 8) {
            Saturdayearnings = Saturdayhours * Hourlywage;
        } else {
            Saturdayearnings = (8 * Hourlywage);
            SaturdayOT = Saturdayhours - 8;
            SaturdayOTearnings = (Saturdayhours - 8) * (Hourlywage * 2);
        }

        if (Sundayhours <= 8) {
            Sundayearnings = Sundayhours * Hourlywage;
        } else {
            Sundayearnings = (8 * Hourlywage);
            SundayOT = Sundayhours - 8;
            SundayOTearnings = (Sundayhours - 8) * (Hourlywage * 2);
        }

        System.out.println();

        /*   System.out.println("Hourly wage : " + Hourlywage);

        System.out.println();

        System.out.printf("Hours worked on Monday       :%5.1f", Mondayhours);
        System.out.println();

        System.out.printf("Hours worked on Tuesday      :%5.1f", Tuesdayhours);
        System.out.println();

        System.out.printf("Hours worked on Wednesday    :%5.1f", Wednesdayhours);
        System.out.println();

        System.out.printf("Hours worked on Thursday     :%5.1f", Thursdayhours);
        System.out.println();

        System.out.printf("Hours worked on Friday       :%5.1f", Fridayhours);
        System.out.println();

        System.out.printf("Hours worked on Saturday     :%5.1f", Saturdayhours);
        System.out.println();

        System.out.printf("Hours worked on Sunday       :%5.1f", Sundayhours);
        System.out.println();

        System.out.println();

        System.out.println("Total Hours Worked          : " + Hoursworked);

        System.out.println();

        System.out.printf("Monday earnings              :$ %7.2f", Mondayearnings);
        System.out.println();

        System.out.printf("Tuesday earnings             :$ %7.2f", Tuesdayearnings);
        System.out.println();

        System.out.printf("Wednesday earnings           :$ %7.2f", Wednesdayearnings);
        System.out.println();

        System.out.printf("Thursday earnings            :$ %7.2f", Thursdayearnings);
        System.out.println();

        System.out.printf("Friday earnings              :$%7.2f", Fridayearnings);
        System.out.println();

        System.out.printf("Saturday earnings            :$%7.2f", Saturdayearnings);
        System.out.println();

        System.out.printf("Sunday earnings              :$%7.2f", Sundayearnings);
        System.out.println();
         */
        Weekdayearnings = Mondayearnings + Tuesdayearnings + Wednesdayearnings + Thursdayearnings + Fridayearnings;
        Weekendearnings = Saturdayearnings + Sundayearnings;
        WeekdayOT = MondayOT + TuesdayOT + WednesdayOT + ThursdayOT + FridayOT;
        WeekendOT = SaturdayOT + SundayOT;
        WeekdayOTearnings = MondayOTearnings + TuesdayOTearnings + WednesdayOTearnings + ThursdayOTearnings + FridayOTearnings;
        WeekendOTearnings = SaturdayOTearnings + SundayOTearnings;

        TotalSalary = Weekdayearnings + Weekendearnings + WeekdayOTearnings + WeekendOTearnings; 

        System.out.println();

        System.out.printf("Weekday regular earnings               :$%7.2f", Weekdayearnings);
        System.out.println();

        System.out.printf("Weekday  overtime earnings             :$%7.2f", WeekdayOTearnings);
        System.out.println();

        System.out.printf("Weekend  regular earnings              :$%7.2f", Weekendearnings);
        System.out.println();

        System.out.printf("Weekday overtime earnings              :$%7.2f", WeekendOTearnings);
        System.out.println();

        System.out.printf("Total Salary                           :$%7.2f\n", TotalSalary);
        // TODO code application logic here
    }

}
