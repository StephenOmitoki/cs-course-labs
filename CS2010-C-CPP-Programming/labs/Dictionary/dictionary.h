#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include <vector>
#include <utility>

using namespace std;


using DICTION = vector<pair<string, int>>;


string getNextWord();
DICTION buildDictionary();

void sortDiction(DICTION &d, bool (*cmp)(string, string));
void sortDiction(DICTION &d, bool (*cmp)(int, int));

void printDictionary(const DICTION &d);
void printHorzHistogram(const DICTION &d);
void printVertHistogram(const DICTION &d);

bool compareStrings(string a, string b);
bool compareInt(int a, int b);
int longestWord(const DICTION &d);

#endif
