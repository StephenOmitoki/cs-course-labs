/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package multiplication.table;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class MultiplicationTable {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int x;
        int product1, product2, product3, product4;

        System.out.println("Multiplication Table");
        System.out.println();

        System.out.println("Enter a number less than 10: ");
        x = input.nextInt();
        
        System.out.println();
        System.out.println("  1 2 3 4");
        product1 = x * 1;
        product2 = x * 2;
        product3 = x * 3;
        product4 = x * 4;
        
        System.out.println("3 " + product1 + " " + product2 + " " + product3 + " " + product4);
        // TODO code application logic here
    }

}
