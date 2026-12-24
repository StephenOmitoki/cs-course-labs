/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package javaapplication12;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class ExampleData {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("Lab3_ExampleData.txt"));
        int a, b, c, d;

        a = inputFile.nextInt();
        b = inputFile.nextInt();
        inputFile.nextLine();

        c = inputFile.nextInt();
        inputFile.nextLine();
        inputFile.nextLine();

        d = inputFile.nextInt();
        d = inputFile.nextInt();

        System.out.println("First number: " + a);
        System.out.println("First number: " + b);
        System.out.println("First number: " + c);
        System.out.println("First number: " + d);

        // TODO code application logic here
    }

}
