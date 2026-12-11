#include "dictionaryV3.h"
#include <cctype>
using namespace std;

WORD getNextWord(DICTION &d) {
    WORD w;
    char ch;
    bool inWord = false;

    cin.get(ch);
    while(!cin.eof()) {
        // Count letters always
        get<0>(d.stats)++;  

        if (isalpha(ch)) {
            w.push_back(ch);  
            inWord = true;
        }
        else if (inWord) {
            return w;
        }
        cin.get(ch);
    }
    return w;
}

void collectStats(DICTION &d) {
    int &letters = get<0>(d.stats);
    int &words   = get<1>(d.stats);
    int &lines   = get<2>(d.stats);

    char ch;

    while(cin.get(ch)) {
        letters++;

        if (ch == '\n')
            lines++;

        if (isalpha(ch))
            d.wordFreq[ch]++;

        cin.unget();
        WORD w = getNextWord(d);

        if (!w.empty()) {
            d.words.insert(w);
            d.longWord.push(w);
            words++;
        }
    }
}

void buildFreqWord(DICTION &d) {
    // We must re-scan from the beginning (assignment style)
    cin.clear();
    cin.seekg(0, ios::beg);

    string w;
    while(true) {
        w = getNextWord(d);
        if(w.empty()) break;

        int count = 0;

        // Count occurrences
        cin.clear();
        cin.seekg(0, ios::beg);
        while(true) {
            string x = getNextWord(d);
            if(x.empty()) break;
            if(x == w) count++;
        }
        d.freqWord.insert(make_pair(count, w));

        cin.clear();
        cin.seekg(0, ios::beg);
    }
}

void printStats(const DICTION &d) {
    cout << "Number of Letters : " << get<0>(d.stats) << "\n";
    cout << "Number of Words   : " << get<1>(d.stats) << "\n";
    cout << "Number of Lines   : " << get<2>(d.stats) << "\n\n";
}

void printLetterHistogram(const DICTION &d) {
    cout << "/--------------\\\n";
    cout << "| Letter Freq  |\n";
    cout << "\\--------------/\n";

    for (auto &p : d.wordFreq) {
        char c = p.first;
        int n  = p.second;

        cout << c << " |";

        int stars = n;
        if (stars > 10) stars = 10;

        for (int i = 0; i < stars; i++)
            cout << '*';

        if (n > 10)
            cout << " (" << (n - 10) << ")";

        cout << "\n";
    }
    cout << "\n";
}

void printDictionary(const DICTION &d) {
    cout << "/------------\\\n";
    cout << "| Dictionary |\n";
    cout << "\\------------/\n";
    cout << "Word        Frequency\n";
    cout << "-------------------------\n";

    for(auto &p : d.freqWord)
        cout << p.second << "    " << p.first << "\n";

    cout << "\n";
}

void printWordHistogram(const DICTION &d) {
    size_t longest = d.longWord.top().size();

    cout << "/------------\\\n";
    cout << "| Histogram  |\n";
    cout << "\\------------/\n";

    for(auto &p : d.freqWord) {
        const string &w = p.second;
        int freq = p.first;

        size_t diff = longest - w.size();
        for (size_t i = 0; i < diff; ++i) cout << ' ';

        cout << w << " | ";
        for(int i = 0; i < freq; ++i) cout << "* ";
        cout << "\n";
    }
}
