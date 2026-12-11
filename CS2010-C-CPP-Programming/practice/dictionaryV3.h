#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include <set>
#include <map>
#include <tuple>
#include <queue>
#include <iostream>

using WORD  = std::string;
using WORD_LIST = std::set<WORD>;
using WORD_FREQ_LIST = std::map<char,int>;
using FREQ_WORD_LIST = std::multimap<int,WORD>;
using COUNTER = std::tuple<int,int,int>;
using LONGEST = std::priority_queue<WORD>;

struct DICTION {
    COUNTER stats;        // letters, words, lines
    WORD_LIST words;      // sorted words
    WORD_FREQ_LIST wordFreq;  
    FREQ_WORD_LIST freqWord;
    LONGEST longWord;
};

WORD getNextWord(DICTION &d);
void collectStats(DICTION &d);
void buildFreqWord(DICTION &d);
void printStats(const DICTION &d);
void printLetterHistogram(const DICTION &d);
void printDictionary(const DICTION &d);
void printWordHistogram(const DICTION &d);

#endif
