/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package Lab4_4;

import java.util.Scanner;
import java.io.File;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab4_4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) throws Exception {
        Scanner inputFile = new Scanner(new File("Lab4_Data.txt"));

        int a, b, c, d, e;

        System.out.println("File Magic output");
        System.out.println();

        inputFile.nextInt();
        inputFile.nextInt();
        a = inputFile.nextInt();
        inputFile.nextLine();
        inputFile.nextLine();

        inputFile.nextInt();
        b = inputFile.nextInt();
        inputFile.nextInt();
        inputFile.nextInt();
        c = inputFile.nextInt();
        inputFile.nextLine();

        d = inputFile.nextInt();
        inputFile.nextInt();
        e = inputFile.nextInt();

        System.out.println("Line 1: " + a);
        System.out.println("Line 2: " + "");
        System.out.println("Line 3: " + b);
        System.out.println("Line 4: " + c);
        System.out.println("Line 5: " + d);
        System.out.println("Line 5: " + e);

        // TODO code application logic here
    }

}
