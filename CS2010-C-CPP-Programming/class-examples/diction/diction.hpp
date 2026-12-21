#ifndef _DICTION_HPP_
#define _DICTION_HPP_

#include <iostream>
#include <set>
#include <map>
#include <string>
#include <cctype>
#include <queue>

struct funcObj
{
    bool operator()(const std::string& a, const std::string& b) { return a.length() < b.length(); }
};


using WORD  = std::string;
using WORD_LIST = std::set<WORD>;
using CHAR_FREQ_LIST = std::map<char,int>;
using FREQ_WORD_LIST = std::multimap<int,WORD>;
using COUNTER = std::tuple<int,int,int>;
using LONGEST = std::priority_queue<WORD,std::vector<WORD>,funcObj>;

struct DICTION {
    COUNTER stats;
    WORD_LIST words;
    CHAR_FREQ_LIST charFreq;
    FREQ_WORD_LIST freqWord;
    LONGEST longWord;
};

void buildDictionary(DICTION &);
void showStats(DICTION &);
void drawHistograms(DICTION &);
#endif