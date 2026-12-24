/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab10_3;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab10_3 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        int array[] = new int[15];
        int counter = 1;
        
        int location = 0;
        int longestSequence = 1;
        
        System.out.println("More Array Processing");
        System.out.println("");
        System.out.println("List");
        
        for (int k = 0; k <= array.length; k++) {
            array[k] = 1 + (int) (Math.random() * 98);
        }
        
        for (int i = 0; i < array.length - 1; i++) {
            System.out.printf("%3d", array[i]);
        }
        System.out.println(" ");
        
        for (int j = 1; j < array.length; j++);
        
        int j = 0;
        if (array[j] >= array[j - 1]) {
            counter++;
            
        } else {
            counter = 1;
        }
        
        if (counter > longestSequence) {
            longestSequence = counter;
            location = j - (longestSequence - 1);
        }
        System.out.println("The length of the sequence is " + longestSequence);
        System.out.println("The location is at " + location);
        
        System.out.print("Longest Increasing Sequence: ");
        int sequence = location + longestSequence;
        for (int k = location; k < sequence; k++) {
            System.out.print(array[k] + "");
        }
        
    }
}
