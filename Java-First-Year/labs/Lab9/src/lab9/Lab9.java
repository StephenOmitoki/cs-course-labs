
package lab9;

import java.util.Scanner;

public class Lab9 {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int north=1, east=2, west = 3, south=4,rand,x=0 ;
        int steps,currentY=0,currentX=0;
        System.out.print("Enter the number of Steps you will like to compute : ");
        steps = input.nextInt();
        //steps =x;
        while (steps > x){
        rand = (int)(Math.random() *4 +1);
        if (rand ==1){
            currentY += 1;
        
        System.out.println(x + "  "+"NORTH (" + currentX + " " +","+currentY +" "+")");
        }
      
        else if(rand == 2){
            currentX += 1; 
       
         System.out.println(x + "  "+"EAST(" + currentX + " " +","+currentY +" "+")");
        }
      else if (rand ==3){
            currentX -= 1;
          
         System.out.println(x + " "+"WEST (" + currentX + " " + ","+currentY +" "+")");
      }
      
        if (rand ==4){
            currentY -= 1;
           
          System.out.println(x + "  "+"SOUTH (" + currentX + " " +","+currentY +" "+")");
        }
    x++;
   
        }
         System.out.println(Math.sqrt ((Math.pow(currentX,currentX )) + Math.pow(currentY, currentY)));
       
    }
    }

