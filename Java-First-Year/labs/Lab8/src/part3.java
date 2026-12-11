
import java.util.Scanner;

public class part3 {

    public static void main(String[] args) {

        Scanner input = new Scanner(System.in);
        int diecheck, counter = 0, dice1, dice2;
        double occurence = 0;
        double prob;
        System.out.println("Probability Testing Program");
        System.out.print("What Die total do you wish to test for: ");
        diecheck = input.nextInt();
        System.out.println("Computed Probability for die throw = " + diecheck);
        System.out.println("Die throws                         Probability");
        while (counter <= 20000) {
            dice1 = (int) (Math.random() * 6 + 1);
            dice2 = (int) (Math.random() * 6 + 1);
            counter++;
            int dieTotal = dice1 + dice2;
            if (diecheck == dieTotal) {
                occurence++;
            }
            if ((counter % 1000) == 0) {
                prob = (occurence / counter);
                System.out.println(counter + "                           " + prob);

            }

        }
    }
}
