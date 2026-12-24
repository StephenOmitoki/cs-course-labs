/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package Lab5_1;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab5_1 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("PaycheckData2.txt"));

        double Hourlywage, Mondayhours, Tuesdayhours, Wednesdayhours, Thursdayhours, Fridayhours, Saturdayhours, Sundayhours, Hoursworked, Mondayearnings, Tuesdayearnings, Wednesdayearnings, Thursdayearnings, Fridayearnings, Saturdayearnings, Sundayearnings, Weekdayearnings, Weekendearnings, TotalSalary;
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

        Mondayearnings = Hourlywage * Mondayhours;
        Tuesdayearnings = Hourlywage * Tuesdayhours;
        Wednesdayearnings = Hourlywage * Wednesdayhours;
        Thursdayearnings = Hourlywage * Thursdayhours;
        Fridayearnings = Hourlywage * Fridayhours;
        Saturdayearnings = Hourlywage * Saturdayhours;
        Sundayearnings = Hourlywage * Sundayhours;

        Weekdayearnings = Mondayearnings + Tuesdayearnings + Wednesdayearnings + Thursdayearnings + Fridayearnings;
        Weekendearnings = Saturdayearnings + Sundayearnings;
        TotalSalary = Weekdayearnings + Weekendearnings;

        System.out.println();

        System.out.println("Hourly wage : " + Hourlywage);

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

        System.out.println();

        System.out.printf("Weekday earnings             :$%7.2f", Weekdayearnings);
        System.out.println();

        System.out.printf("Weekend earnings             :$%7.2f", Weekendearnings);
        System.out.println();

        System.out.printf("Total Salary                 :$%7.2f\n", TotalSalary);

        // TODO code application logic here
    }

}
