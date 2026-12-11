package lab8;

import java.util.Scanner;

public class Lab8 {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        double x;
        int num;
        System.out.println("Harmonic Numbers");
        System.out.print("Enter the harmonic number that you wish to compute: ");
        num = input.nextInt();
        double k = 1;
        double y = 1;
        double sum = 0;
        while (k <= num) {
            x = (1 / k);
            sum += x;
            k++;
            System.out.println("k = " + (k - 1) + " term = " + x + " Harmonic Value = " + (sum));

        }

    }
}
