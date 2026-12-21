import java.util.Scanner;
public class lab8_5 {
    

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int arrayIndex;
        int sum = 0;

        int randList[] = new int[10];

        for (arrayIndex = 0; arrayIndex < 10; arrayIndex++) {

            randList[arrayIndex] = (int) (Math.random() * 9 + 1);// rand ints for list
            // System.out.println(randList[arrayIndex]);

            sum += randList[arrayIndex];//put array into a index

        }

        int maxIndex;
        int minIndex;

        int listIndex;

        double Avg;
        int avgIndex;

        int min = randList[0];//at 0
        int max = randList[0];//at 0

        for (int index = 1; index < randList.length; index++) {//array 

            if (randList[index ] > max) {//if rand int is > max set it to max

                max = randList[index ]; // >value set to max after sorting the array

            }
            if (randList[index ] < min) {//if rand int is < min set it to min

                min = randList[index];//smallest value of array gets set to min

            }

        }

        

        Avg = ((double) (sum)) / ((double) (arrayIndex));//find the average of the list

        int count = 0;//set to 0

        for (avgIndex = 0; avgIndex < randList.length - 1; avgIndex++) {//array

            if (randList[avgIndex] > Avg) {

                count++;// increase count by 1

            }

        }

        System.out.println("Working with Arrays");

        System.out.println();

        System.out.print("List  = ");

        for (arrayIndex = 0; arrayIndex < randList.length; arrayIndex++) {//array

            System.out.print(" " + randList[arrayIndex] + " ");//print the list of intigers

        }
        System.out.println();

        System.out.println("         Average   Minimum   Maximum   Above Average");
        System.out.printf("List  =      %2.1f        %2d         %2d             %2d", Avg, min, max, count);// format print each variable 
        System.out.println();

    }

}
