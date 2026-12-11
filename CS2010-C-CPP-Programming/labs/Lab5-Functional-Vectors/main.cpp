/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include "dictionary.h"


using namespace std;

// type alias for a vector of pairs (word, frequency)
using DICTION = vector<pair<string, int>>;




int main()
{
	DICTION d;   // holds words and their counts

	d = buildDictionary();   // read words from input and count their frequency

	cout << "\n/--------------\\\n";
	cout << "| Dictionary   |\n";
	cout << "\\--------------/\n\n";

	cout << "Word   Frequency\n";
	cout << "---------------------\n";
	printDictionary(d);      // print unsorted word list

	printHorzHistogram(d);   // display horizontal histogram
	printVertHistogram(d);   // display vertical histogram

	cout << "\n/--------------\\\n";
	sortDiction(d, compareStrings);   // sort alphabetically by word

	cout << "Word   Frequency\n";
	cout << "---------------------\n";
	printDictionary(d);      // print words sorted alphabetically

	cout << "\n/--------------\\\n";
	sortDiction(d, compareInt);       // sort by frequency (lowest to highest)

	cout << "Word   Frequency\n";
	cout << "---------------------\n";
	printDictionary(d);      // print words sorted by frequency


	
	// string word;
	// while(true) {
	// 	word = getNextWord();
	// 	if (word == "") break;
	// 	cout << word << endl;
	// }

	//longestWord(d); 

	return 0;
}
