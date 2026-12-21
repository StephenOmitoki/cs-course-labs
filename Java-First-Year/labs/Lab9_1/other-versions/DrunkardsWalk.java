import java.util.Scanner;
import java.util.Random;

public class DrunkardsWalk {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        Random random = new Random();

        // Prompt user to enter the number of steps
        System.out.print("Enter the number of steps: ");
        int N = scanner.nextInt();

        int x = 0; // x-coordinate
        int y = 0; // y-coordinate
        int directionNumber; // To store the random number for direction
        String direction = ""; // To store the direction as a string

        // Header for the output
        System.out.println("\nDrunkard walk\n");
        System.out.println("Step\tDirection\t\tLocation");

        // Simulate the walk
        for (int step = 1; step <= N; step++) {
            directionNumber = random.nextInt(4); // Random number between 0 and 3

            // Determine the direction based on the random number
            if (directionNumber == 0) {
                y++; // North
                direction = "NORTH";
            } else if (directionNumber == 1) {
                x++; // East
                direction = "EAST";
            } else if (directionNumber == 2) {
                y--; // South
                direction = "SOUTH";
            } else if (directionNumber == 3) {
                x--; // West
                direction = "WEST";
            }

            // Print the current step, direction, and location
            System.out.printf("%d\t%s\t\t(%d, %d)\n", step, direction, x, y);
        }

        // Compute the distance from the lamp post using Pythagorean theorem
        double distance = Math.sqrt(x*x + y*y);

        // Print the final distance
        System.out.printf("\nDistance to lamp post = %.2f steps\n", distance);
    }
}