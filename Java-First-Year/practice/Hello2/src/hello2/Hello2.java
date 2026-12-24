/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
package hello2;

/**
 *
 * @author Stephen Omitoki
 */
public class Hello2 {

    /**
     * @param args the command line arguments
     */
    public static void main(String[] args) {
        int tmpX;
        System.out.println("This is Hello2");
        System.out.println();
        System.out.println("There should be blank line above this one");
        System.out.println();
        tmpX = 112;

        System.out.println("I can also print numbers : ");
        System.out.println(tmpX);
        System.out.println();

        System.out.println("I can print numbers on the same line : " + tmpX);
        tmpX = 555;
        System.out.print("A different way to print numbers on the same line ");
        System.out.println(tmpX);
        System.out.println();
        System.out.println("Hope you understand what we just did!");

    }

}
