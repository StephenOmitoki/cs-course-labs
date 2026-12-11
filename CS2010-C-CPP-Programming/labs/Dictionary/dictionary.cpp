#include "dictionary.h"
#include <iostream>
#include <cctype>     // for isalpha(), tolower()
#include <string>
#include <vector>
#include <utility>    // for pair
#include <algorithm>  // for sort()

using namespace std;



// reads the next word from input, skipping punctuation and spaces
string getNextWord() {
	string w;
	char ch;
	bool inWord = false;

	while (cin.good())  {
		ch = cin.get();

		if (isalpha(ch)) {                 // if character is a letter
			w.push_back(tolower(ch));     // store lowercase version
			inWord = true;
		}
		else if (inWord) {                // end of a word
			return w;
		}
	}

	// return last word if input ended during a word
	if (inWord)
		return w;

	return ""; // no word found
}


// builds a dictionary of words and their frequencies
DICTION buildDictionary() {
	DICTION dict; // vector of <word, count>
	string word;

	while(true) {
		word = getNextWord();
		if (word == "") break; // end of input

		bool found = false;
		for(auto &p : dict) {
			if (p.first == word) {
				p.second++;      // word exists, increase count
				found = true;
				break;
			}
		}

		if (!found)
			dict.push_back(make_pair(word, 1)); // add new word
	}

	return dict;
}


// helper comparison functions
bool compareStrings(string a, string b) {
	return a < b;
}

bool compareInt(int a, int b) {
	return a < b;
}


// comparison for sorting dictionary by word
bool sortStrings(const pair<string, int> &a, const pair<string, int> &b) {
	return compareStrings(a.first, b.first);
}

// comparison for sorting dictionary by frequency
bool sortInt(const pair<string, int> &a, const pair<string, int> &b) {
	return compareInt(a.second, b.second);
}


// sort dictionary alphabetically
void sortDiction(DICTION &d, bool(*cmp)(string, string)) {
	sort(d.begin(), d.end(), sortStrings);
}

// sort dictionary by frequency
void sortDiction(DICTION &d, bool(*cmp)(int, int)) {
	sort(d.begin(), d.end(), sortInt);
}


// finds the highest frequency in dictionary
int longestWord(const DICTION &d) {
	int max = 0;
	for(auto &p: d)
		if (p.second > max)
			max = p.second;

	return max;
}


// prints horizontal histogram of word counts
void printHorzHistogram(const DICTION &d) {
	cout << "\n/------------------\\\n";
	cout << "|  Horz Histogram  |\n";
	cout << "\\------------------/\n\n";

	for (auto &p : d) {
		cout << p.first;

		int pad = 8 - p.first.length();   // align columns
		if (pad < 1) pad = 1;
		for (int i = 0; i < pad; ++i)
			cout << ' ';

		cout << "|";

		int freq = p.second;
		int stars = freq;                 // limit stars to 20 max
		if (stars > 20) stars = 20;

		for (int i = 0; i < stars; ++i)
			cout << '*';

		if (p.second > 20)
			cout << " (" << p.second - 20 << ")"; // extra count beyond 20

		cout << endl;
	}
}


// prints vertical histogram of word counts
void printVertHistogram(const DICTION &d) {
	cout << "\n/------------------\\\n";
	cout << "|  Vert Histogram  |\n";
	cout << "\\------------------/\n";

	int maxFreq = 0;
	for (int i = 0; i < d.size(); ++i)
		if (d[i].second > maxFreq)
			maxFreq = d[i].second;

	// print rows from top (maxFreq) to bottom (1)
	for (int level = maxFreq; level > 0; --level) {
		for (int i = 0; i < d.size(); ++i) {
			if (d[i].second >= level)
				cout << "  *  ";
			else
				cout << "     ";
		}
		cout << endl;
	}

	// bottom separator
	for (int i = 0; i < d.size(); ++i)
		cout << "-----";
	cout << endl;

	// print words under each column
	for (int i = 0; i < d.size(); ++i) {
		string w = d[i].first;
		if (w.length() > 4)
			w = w.substr(0, 4);  // shorten long words
		int pad = 5 - w.length();
		cout << w;
		for (int j = 0; j < pad; ++j)
			cout << ' ';
	}
	cout << endl << endl;
}


// prints dictionary word and frequency list
void printDictionary(const DICTION &d) {
	for (auto &p : d)
		cout << p.first << " : " << p.second << endl;
}
