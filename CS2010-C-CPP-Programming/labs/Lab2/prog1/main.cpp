/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby,
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>

extern int quarters;
extern int dimes;
extern int nickels;
extern int pennies;



int main () {

	int purchase_amount;
	int change;

	std::cout << "Enter amount in pennies (Make sure it's less than 100) : "; //user enters purchase amount
	std::cin >> purchase_amount; // my program takes in the purchase amount

	change = 100 - purchase_amount; // the change is 100 - the purchase amount

	int num_quarters = change / quarters; // the program starts sorting the change to Quarters, Dimes, Nickels and Dimes
	change = change % quarters;

	int num_dimes = change / dimes;
	change = change % dimes;

	int num_nickels = change / nickels;
	change = change % nickels;

	int num_pennies = change;

	std::cout << "Your change is : ";

	std::cout << "Quarters: " << num_quarters << std::endl ; //prints out the sorted change
	std::cout << "Dimes: " << num_dimes << std::endl;
	std::cout << "Nickels: " << num_nickels << std::endl;
	std::cout << "Pennies: " << num_pennies << std::endl;



	return 0;
}