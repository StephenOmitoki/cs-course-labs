package lab9;

import java.util.Scanner;

public class part2 {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        String Anwsers, AnwserKey;
        int i = 0, correct = 0;
        int score = 0;
        System.out.print("Enter the Anwser Key : ");
        AnwserKey = input.next();
        System.out.print("Enter the Quiz anwsers : ");
        Anwsers = input.next();

        while (i < AnwserKey.length()) {

            if (AnwserKey.charAt(i) == Anwsers.charAt(i)) {
                correct++;}
                i++;
                
            }

        

        System.out.println("Quiz Score : " + correct + " out of " + AnwserKey.length() + " Correct");

    }
}
