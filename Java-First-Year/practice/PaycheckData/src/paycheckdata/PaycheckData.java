/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package paycheckdata;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class PaycheckData {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("PaycheckData.txt"));

        double Hourlywage, Mondayhours, Tuesdayhours, Wednesdayhours, Thursdayhours, Fridayhours, Saturdayhours, Sundayhours, Hoursworked, Mondayearnings, Tuesdayearnings, Wednesdayearnings, Thursdayearnings, Fridayearnings, Saturdayearnings, Sundayearnings, Weekdayearnings, Weekendearnings, TotalSalary;

        System.out.println("Employee Paystub");
        System.out.println();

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

        System.out.println("Hours worked on Monday : " + Mondayhours);
        System.out.println("Hours worked on Tuesday : " + Tuesdayhours);
        System.out.println("Hours worked on Wednesday : " + Wednesdayhours);
        System.out.println("Hours worked on Thursday : " + Thursdayhours);
        System.out.println("Hours worked on Friday : " + Fridayhours);
        System.out.println("Hours worked on Saturday : " + Saturdayhours);
        System.out.println("Hours worked on Sunday : " + Sundayhours);

        System.out.println();

        System.out.println("Total Hours Worked : " + Hoursworked);

        System.out.println();

        System.out.println("Monday earnings: " + "$" + Mondayearnings);
        System.out.println("Tuesday earnings: " + "$" + Tuesdayearnings);
        System.out.println("Wednesday earnings: " + "$" + Wednesdayearnings);
        System.out.println("Thursday earnings: " + "$" + Thursdayearnings);
        System.out.println("Friday earnings: " + "$" + Fridayearnings);
        System.out.println("Saturday earnings: " + "$" + Saturdayearnings);
        System.out.println("Sunday earnings: " + "$" + Sundayearnings);

        System.out.println();

        System.out.println("Weekday earnings: " + "$" + Weekdayearnings);
        System.out.println("Weekend earnings: " + "$" + Weekendearnings);

        System.out.println();
        System.out.println("Total Salary: " + "$" + TotalSalary);

        // TODO code application logic here
    }

}
