import java.util.Scanner;

public class Lab6_4 {
    public static void main(String[] args){
        Scanner input = new Scanner(System.in);
        int rock, paper, scissors, userSelection, aiSelection;
        String aiWeapon, userWeapon;
        
        System.out.println("Choices are     1: Rock");
        System.out.println("                2: Paper");
        System.out.println("                3: Scissors");
        
        aiSelection = (int) (Math.random()*3) +1;
        
        rock = 1;
        paper = 2;
        scissors = 3; 
        
        System.out.println();
        System.out.print("Which do you choose (1,2,3) : ");
        userSelection = input.nextInt();
        System.out.println();
        
        if (userSelection == 1){
            if(aiSelection == 1){
                userWeapon = "rock";
                aiWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("we tie");
            }
            else if(aiSelection == 2){
                userWeapon = "rock";
                aiWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("I win");
            }
            else if(aiSelection == 3){
                userWeapon = "rock";
                aiWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("You win");
            }
        }
        
        if (userSelection == 2){
            if(aiSelection == 1){
                userWeapon = "paper";
                aiWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("You win");
            }
            else if(aiSelection == 2){
                userWeapon = "paper";
                aiWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("We Tie");
            }
            else if(aiSelection == 3){
                userWeapon = "paper";
                aiWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("I Win");
            }
        }
        
        if (userSelection == 3){
            if(aiSelection == 1){
                userWeapon = "scissors";
                aiWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("I Win");
            }
            else if(aiSelection == 2){
                userWeapon = "Scissors";
                aiWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("You Win");
            }
            else if(aiSelection == 3){
                userWeapon = "scissors";
                aiWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + aiWeapon + "   : ");
                System.out.println("We Tie");
            }
        }
    }
}
