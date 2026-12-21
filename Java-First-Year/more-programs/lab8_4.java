
import java.util.Scanner;
public class lab8_4 {
   
        public static void main(String[] args) {
        Scanner input = new Scanner(System.in);

        int patternNum;
        int numRows = 0;
        int num;

        boolean runAgain = true;
        boolean inputValid = false;

        String userRunAgain;

        System.out.println("Pattern Generator Program (PGP)");
        System.out.println();

        while (runAgain = true) {//run while runagain=true 

            System.out.print("Choose a pattern ( 1 - 4 ) : ");//user
            patternNum = input.nextInt();
            /**/
            if (((patternNum >= 1) && (patternNum <= 4))) { //If statement, to determine if pattern chosen is 1-4

                System.out.print("How many rows ( 3 - 9 ) : ");//input number of rows 
                numRows = input.nextInt();//user input

                System.out.println();

                if ((numRows >= 3) && (numRows <= 9)) { //If statement, to determine if the number of rows is 3-9

                    inputValid = true;//aslong as its within the boundrys its true

                } else {

                    System.out.println("Incorrect - must be between 3-9");//invalid row input

                }

            } else {

                System.out.println("Incorrect - must be between 1-4");//invalid pattern input

            }
            /**/
            if (inputValid = true) {//proceed if inputvalid = true

                //Put 'for loop' for row outside of switch
                for (int row = 0; row < numRows; row++) {//loop

                    switch (patternNum) {//user input for pattern

                        case 1:

                            num = 0;

                            for (int col = numRows - row; col <= numRows; col++) {//array

                                num++;

                                System.out.print(num + " ");//print num

                            }

                            System.out.println();

                            break;
                        case 2:

                            num = 0;

                            for (int col = numRows - row; col > 0; col--) {//array

                                num++;

                                System.out.print(num + " ");//print num

                            }
                            System.out.println();

                            break;

                        case 3:

                            num = numRows;//user number of inputs = num

                            for (int col = 0; col < numRows; col++) {// array
                                if (col < numRows - row - 1) {
                                    System.out.print(" ");
                                } else {
                                    System.out.print(num);
                                }
                                System.out.print(" ");

                                num--;
                            }

                            System.out.println();

                            break;
                        case 4:

                            num = 1;

                            for (int col = 0; col < numRows; col++) {//array
                                if (col >= row) {
                                    System.out.print(num);
                                    num++;
                                } else {
                                    System.out.print(" ");
                                }
                                System.out.print(" ");

                            }

                            System.out.println();

                            break;

                    }

                }

            }

            System.out.println();

            System.out.print("Do you wish to do another (Y/N)? : ");
            userRunAgain = input.next();

            userRunAgain = userRunAgain.toLowerCase();

            if (userRunAgain.equals("y")) {//re run the program
                runAgain = true;
            }
            if(userRunAgain.equals("n")) {
                runAgain = false;//break out of the loop
                System.out.println("Thank you for using - PGP");
           break; } 
            
            

        }

    }

}
 
