
/*
 * Stephen Omitoki
 * CS1150
 * Lab1_1
 * Date: January 15, 2024
 */
package labtask1;

import java.util.Random;
import java.util.Scanner;

public class LabTask1 {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        Random random = new Random();

        System.out.print("Enter the number of balls to drop: ");
        int numberOfBalls = input.nextInt();
        System.out.print("Enter the number of slots in the bean machine: ");
        int numberOfSlots = input.nextInt();

        int[] slots = new int[numberOfSlots];

        for (int i = 0; i < numberOfBalls; i++) {
            int rightMoves = 0;
            StringBuilder path = new StringBuilder();

            for (int j = 0; j < numberOfSlots - 1; j++) {
                if (random.nextBoolean()) {
                    path.append("R");
                    rightMoves++;
                } else {
                    path.append("L");
                }
            }

            System.out.println(path);
            slots[rightMoves]++;
        }

        int max = 0;
        for (int slot : slots) {
            if (slot > max) {
                max = slot;
            }
        }

        for (int level = max; level > 0; level--) {
            for (int i = 0; i < slots.length; i++) {
                if (slots[i] >= level) {
                    System.out.print("0");
                } else {
                    System.out.print(" ");
                }
            }
            System.out.println();
        }
    }
}
