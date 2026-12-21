import java.util.Scanner;

public class SimpleCalculator {

    
    public static void main(String[] args) {
     Scanner input = new Scanner (System.in);   
     
     int x;
     int y;
     int multiplication;
     int subtraction;
     int addition;
     int division;
     int remainder;
     
     String tmp;
     
     System.out.println(" Integer Math Calculator Program");
     System.out.println();
     
     System.out.println("Operations Avaliable ");
     System.out.println();
     
     System.out.println("+    Addition" );
     System.out.println("-    Subtraction");
     System.out.println("*    Multiplication");
     System.out.println("/    Division");
     System.out.println("%    Remainder");
     
     System.out.print("Which operation do you wish : ");
     
    
     
     
     //addition
     tmp = input.next();
     if (tmp.charAt(0) =='+'){
     System.out.print("Enter the value for x        : ");
     x = input.nextInt();
     System.out.print("Enter the calue for y        : ");
     y = input.nextInt();
     addition = x + y;
     System.out.println("x + y = " + addition);}
     
     //subtraction
     else if (tmp.charAt(0) == '-'){
     System.out.print("Enter the value for x        : ");
     x = input.nextInt();
     System.out.print("Enter the calue for y        : ");
     y = input.nextInt();
     subtraction = x - y;
     System.out.println("x - y = " + subtraction);}
     
     //multiplication
     else if (tmp.charAt(0) == '*'){
     System.out.print("Enter the value for x        : ");
     x = input.nextInt();
     System.out.print("Enter the calue for y        : ");
     y = input.nextInt();
     multiplication = x * y;
     System.out.println("x * y = " + multiplication);}
     
     //division
    else if (tmp.charAt(0) == '/'){
     System.out.print("Enter the value for x        : ");
     x = input.nextInt();
     System.out.print("Enter the calue for y        : ");
     y = input.nextInt();
     division = x / y;
     System.out.println("x / y = " + division);}
     
     //remainder or modulo
    else if (tmp.charAt(0) == '%'){
     System.out.print("Enter the value for x        : ");
     x = input.nextInt();
     System.out.print("Enter the calue for y        : ");
     y = input.nextInt();
     remainder = x % y;
     System.out.println("x % y = " + remainder);}
     
     
    
     
     
     
    }
    
}
