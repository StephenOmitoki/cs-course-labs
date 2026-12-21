import java.util.Scanner;

public class GroundBeef {

    
    public static void main(String[] args) {
      Scanner input = new Scanner(System.in);
      
      double price;      // reserve spaces for integers
      double pounds2;
      double price2;
      double pounds;
      double cost;
      double cost2;
      
      //Get input from user
      System.out.print("Price per pound first package           : ");
      price = input.nextDouble();
      
      System.out.print("Percent lean beef for first package     : ");
      pounds = input.nextDouble();
      
      System.out.println();
      
      System.out.print("Price per pound second package          : ");
      price2 = input.nextDouble();
      
      System.out.print("Percent lean beef for second package    : ");
      pounds2 = input.nextDouble();
      
      cost = price / pounds * 100 ;
      cost2 = price2 / pounds2 * 100;
      
      //output results
      System.out.println();
      System.out.printf("First package costs per pound of lean : $" + cost);
      
      System.out.printf("Second package cost per pound of lean : $" + cost2);
      
      System.out.println();
      System.out.printf("First package is the better value !");
      
      
      
    }
    
}
