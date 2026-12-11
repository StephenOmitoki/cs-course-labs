
import java.util.Scanner;

public class part2 {

    public static void main(String[] args) {

        Scanner input = new Scanner(System.in);
        int a, b, result, user, operator, ask = 1, correct = 0;

        System.out.println("Arithmetic Practice Program ");

        System.out.print("How many questions do you wish to try : ");
        int numQ = input.nextInt();
        while (ask <= numQ) {
            operator = (int) (Math.random() * 5);
            a = (int) (Math.random() * 20 + 1);
            b = (int) (Math.random() * 20 + 1);

            if (operator == 0) {
                result = a + b;
                System.out.print("Question :" + a + " " + "+" + b + " " + "=");
                user = input.nextInt();
                if (user == result) {
                    System.out.println("Correct!");
                    correct++;
                } else {
                    System.out.println("You are wrong!,the correct anwser is " + result);
                }
            } else if (operator == 1) {
                result = a - b;
                System.out.print("Question : " + a + "-" + b + " " + "=");
                user = input.nextInt();
                if (user == result) {
                    System.out.println("Correct!");
                    correct++;
                } else {
                    System.out.println("You are wrong!,the correct anwser is " + result);
                }
            } else if (operator == 2) {
                result = a * b;
                System.out.print("Question : " + a + "*" + b + " " + "=");
                user = input.nextInt();
                if (user == result) {
                    System.out.println("Correct!");
                    correct++;
                } else {
                    System.out.println("You are wrong!,the correct anwser is " + result);
                }
            } else if (operator == 3) {
                result = a / b;
                System.out.print("Question : " + a + "/" + b + " " + "=");
                user = input.nextInt();
                if (user == result) {
                    System.out.println("Correct!");
                    correct++;
                } else {
                    System.out.println("You are wrong!,the correct anwser is " + result);
                }

            } else if (operator == 4) {
                result = a % b;
                System.out.print("Question : " + a + "%" + b + " " + "=");
                user = input.nextInt();
                if (user == result) {
                    System.out.println("Correct!");
                    correct++;
                } else {
                    System.out.println("You are wrong!,the correct anwser is " + result);
                }
            }

            ask++;

        }
        System.out.println("You got " + correct + " correct anwser out of " + numQ + " questions given");
    }
}
