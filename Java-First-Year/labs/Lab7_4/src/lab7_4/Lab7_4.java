/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package lab7_4;

import java.util.Scanner;

/**
 *
 * @author Stephen Omitoki
 */
public class Lab7_4 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        int rock, paper, scissors, userSelection, computerSelection;
        String computerWeapon, userWeapon;

        System.out.println("Choices are     1: Rock");
        System.out.println("                2: Paper");
        System.out.println("                2: Scissors");

        computerSelection = (int) (Math.random() * 3) + 1;

        rock = 1;
        paper = 2;
        scissors = 3;

        System.out.println();
        System.out.print("Which do you choose (1,2,3) : ");
        userSelection = input.nextInt();
        System.out.println();

        if (userSelection == 1) {
            if (computerSelection == 1) {
                userWeapon = "rock";
                computerWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("We tie");
            } else if (computerSelection == 2) {
                userWeapon = "rock";
                computerWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("I win");
            } else if (computerSelection == 3) {
                userWeapon = "rock";
                computerWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("You win");

            }
        }

        if (userSelection == 2) {
            if (computerSelection == 1) {
                userWeapon = "paper";
                computerWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("You win");
            } else if (computerSelection == 2) {
                userWeapon = "paper";
                computerWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("We tie");
            } else if (computerSelection == 3) {
                userWeapon = "paper";
                computerWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("I win");
            }
        }
        if (userSelection == 3) {
            if (computerSelection == 1) {
                userWeapon = "scissors";
                computerWeapon = "rock";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("I win");
            } else if (computerSelection == 2) {
                userWeapon = "scissors";
                computerWeapon = "paper";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("You win");
            } else if (computerSelection == 3) {
                userWeapon = "scissors";
                computerWeapon = "scissors";
                System.out.print("You picked " + userWeapon + " and I picked " + computerWeapon + "   : ");
                System.out.println("We tie");

// TODO code application logic here
            }

        }
    }
}
