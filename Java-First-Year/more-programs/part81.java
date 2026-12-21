
package com.mycompany.lab8;
import java.util.Scanner;
public class part81 {
     public static void main(String args[]) {
       Scanner input = new Scanner(System.in);

int mystery1,mystery2, a, b, c, d;
       

int count = 0;      
while (count < 7){
    mystery1 = (int)(Math.random()*100)+ 1; // random int
System.out.println("Pick a number between 1-100");
         System.out.println("");
System.out.print("Guess 1 : "+ mystery1);//math random guess
         System.out.println("");
        


    System.out.println(""); 
    System.out.println("Was my guess ");
    System.out.println("1 - Too high");
    System.out.println("2 - Too low");
    System.out.println("3 - correct"); //asking user for choice
         
    System.out.print("Human Choice : "); //user input
    b = input.nextInt();

    

    if (b == 1) {
        System.out.println("I will try again");//user picks 
}
        else if (b == 2){
             System.out.println("I will try again"); 
}
            else {
            System.out.println("I win");
           
              break;
}
    
    count++;// add one to count out of 7
}

}}