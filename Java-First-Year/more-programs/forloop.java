import java.util.Scanner;

public class forloop {

    
    public static void main(String[] args) {
        
        Scanner input = new Scanner(System.in);
        
        //int i,j,a,fact;
        int maxcol;
        
        System.out.print("Enter the maxcol : ");
        maxcol = input.nextInt();
//    a=5;
//    for(i = 0; i <= a; i++){
//        fact = 1;
//        for ( j = 1; j <= i; j++ ) {
//         fact = fact * j;
// }
// System.out.println(i + "! is " +fact);
        for (int i = 0; i<=maxcol; i++){
           // System.out.printf("%5d, maxcol");
            System.out.println();
        } 
        for (int outer = 0; outer <= maxcol; outer ++){
            System.out.println(outer + " + : ");
        
        for (int i = 0; i <=3; i++){
            System.out.println(outer * 1);
        }
        }
       System.out.println();
        }
    }
    

