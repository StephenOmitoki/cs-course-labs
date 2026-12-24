/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab10_2;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab10_2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        System.out.println("Array Processing");
        
        int[] arr1 = new int[15];
        int[] even_arr = new int[15];
        int[] odd_arr = new int[15];
        
        for (int i = 0; i < arr1.length; i++);
        {
            int i = 0;
            arr1[i] = (int) (Math.random() * 99) + 1;
        }
        
        System.out.print("Initial List: ");
        for (int j = 0; j < arr1.length; j++) {
            System.out.print(arr1[j] + " ");
        }
        System.out.println();
        
        int evenCount = 0;
        int oddCount = 0;
        
        for (int k = 0; k < arr1.length; k++) {
            if (arr1[k] % 2 == 0) {
                even_arr[evenCount] = arr1[k];
                evenCount++;
            } else {
                odd_arr[oddCount] = arr1[k];
                oddCount++;
                
            }
        }
        System.out.print("Even Odd: ");
        for (int m = 0; m < evenCount; m++) {
            System.out.print(even_arr[m] + "");
            
        }
        
        for (int n = 0; n < oddCount; n++) {
            System.out.print(odd_arr[n] + "");
            
        }
        // TODO code application logic here
    }
    
}
