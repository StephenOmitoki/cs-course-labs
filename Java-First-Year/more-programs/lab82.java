
package com.mycompany.lab8;
import java.util.Scanner;
public class lab82 {



    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int comGuess; // computer 
        int userReply; // 1 - 2 - 3 
        int numGuess; // count value==1
        int numRounds; // total of 7 possible times 
        int min = 1; // min for the random int
        int max = 100; // max for random int
        boolean win = false;

        numRounds = 7;//7total
        numGuess = 1;// number of attemps 

        System.out.println("Pick a number between 1 .. 100");
        System.out.println();

        comGuess = (int) (Math.random() * max + min);//computer guess

        while (numRounds > 0) {//start rounds 0 - 7

            System.out.printf("Guess %1d : %3d", numGuess, comGuess);//number of guesses and randome computed number
            System.out.println();
            System.out.println("Was my guess:");
            System.out.println("1 - Too High");
            System.out.println("2 - Too Low");
            System.out.println("3 - Correct");
            System.out.println();
            System.out.print("Response : ");
            userReply = input.nextInt();
            System.out.println();

            numGuess++;//add one to number of guess

            switch (userReply) {// use switch multi break branch
                case 1:
                    max = comGuess;
                   comGuess = (int) (((Math.random() * (max - min)) + min) + 0.5);//if number is greater then computed number add half 
                    break;
                case 2:
                    min = comGuess;
                    comGuess = (int)(((Math.random() * (max - min)) + min)+0.5);//if number is less then computed number
                    break;
                case 3:
                    win = true;//if user selects 3 computer wins 
                    numRounds = 1;//round = 1

            }

            numRounds--;//reset 

        }
        if(win==true){
            System.out.println("I won");//if win = true compiter wins if not they lose
        }
        else{
            System.out.println("I lose");
        }

    }

}
