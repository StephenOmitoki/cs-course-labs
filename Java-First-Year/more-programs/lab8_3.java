package com.mycompany.lab8;
import java.util.Scanner;
import java.io.File;
public class lab8_3 {
    public static void main(String args[] ) throws Exception {
    Scanner inputFile = new Scanner(new File("QuizData.txt"));
    
    int digit = 0;
    int length;
    String key;
    String answers;
    int correct = 0;
    
    
    String title = inputFile.nextLine();//input first line in the file
        System.out.println(title); //ma 2222 advance 
    
    int total_quizes = inputFile.nextInt();//total quizes 
    System.out.println(total_quizes);
    
    key = inputFile.next();//assign the answer key to a variable 
    length = key.length();//display  
    
    for (int count = 0; count < total_quizes; count++){//
        answers = inputFile.next();
  
            for (digit = 0; digit < length; digit++){
                if (key.charAt(digit) == answers.charAt(digit)) {
                    correct++;  // if correct add one to correct
                }
            }        
        String first_name = inputFile.next();//names
        String last_name = inputFile.next();//last names
        String name = first_name + " " + last_name;//print
        System.out.println(correct + "  :  " + name);//number of correct + name
        correct = 0;//set count to 0
    }
}
}