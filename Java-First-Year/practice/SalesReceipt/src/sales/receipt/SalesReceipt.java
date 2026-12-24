/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package sales.receipt;

/**
 *
 * @author Stephen Omitoki
 */
import java.util.Scanner;

public class SalesReceipt {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        double price, gst, total, tendered, changedue, sum, product;

        System.out.println("Sales Receipt");

        System.out.println("Enter the price of the item: ");
        price = input.nextDouble();
        gst = price * 0.05;
        total = price + gst;

        System.out.println();
        System.out.println(" Price : " + price);
        System.out.println(" GST : " + gst);
        System.out.println(" Total : " + total);
        System.out.println();

        System.out.println("Enter the amount entered: ");
        tendered = input.nextDouble();
        System.out.println();
        changedue = tendered - total;

        System.out.println("Change Due: " + changedue);
        System.out.println();
        System.out.println("Thank you and have a nice day!");
// TODO code application logic here
    }

}
