/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hello4;

/**
 *
 * @author Stephen Omitoki
 */
import java.util.Scanner;

public class Hello4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        // TODO code application logic here

        Scanner input = new Scanner(System.in);

        double length;
        double width;
        double area, perimeter;

        System.out.println("This program will compute the area and perimeter of rectangles");
        System.out.println("");

        System.out.print("Please enter the rectangle width: ");
        width = input.nextDouble();

        System.out.print("Please enter the rectangle length: ");
        length = input.nextDouble();

        System.out.println();

        area = length * width;
        perimeter = 2 * (length + width);
        System.out.println("The area of your rectangle is : " + area);
        System.out.println("The perimeter of your rectangle is : " + perimeter);
        System.out.println();

    }
}
