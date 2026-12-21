#include <iostream>
#include <fstream>
#include <set>
#include <map>
#include <tuple>
#include <queue>
#include <string>
#include <iomanip>
#include <algorithm>
#include <vector>

using namespace std;

using WORD = string;
using WORD_LIST = set<WORD>;
using WORD_FREQ_LIST = map<char, int>;
using FREQ_WORD_LIST = multimap<int, WORD_LIST>;
using COUNTER = tuple<int, int, int>;
using LONGEST = priority_queue<WORD>;

struct DICTION {
	COUNTER stats;
	WORD_LIST words;
	WORD_FREQ_LIST wordFreq;
	map<WORD, int> wordFrequency;
	LONGEST longWord;
};

WORD getNextWord(istream& in) {
	WORD w;
	char ch;
	bool inWord = false;

	while (in.get(ch)) {
		if (isalpha(ch)) {
			w.push_back(ch);
			inWord = true;
		}
		else if (inWord) {
			return w;
		}
	}
	return w;
}

void processText(DICTION &d, istream &in) {
	for (char ch = 'a'; ch <= 'z'; ++ch) {
		d.wordFreq[ch] = 0;
		d.wordFreq[char(toupper(ch))] = 0;
	}

	string line;
	while (getline(in, line)) {
		get<2>(d.stats)++;
		istringstream lineStream(line);
		WORD word;
		while ((word = getNextWord(lineStream)) != "") {
			get<1>(d.stats)++;
			d.words.insert(word);
			d.wordFrequency[word]++;
			d.longWord.push(word);
			for (char c : word) {
				d.wordFreq[c]++;
				get<0>(d.stats)++;
			}
		}
	}
}

void displayResults(const DICTION &d) {
	cout << "/--------------\\\n";
	cout << "| Text Stats   |\n";
	cout << "\\--------------/\n";
	cout << "Number of Letters: " << get<0>(d.stats) << endl;
	cout << "Number of Words: "   << get<1>(d.stats) << endl;
	cout << "Number of Lines: "   << get<2>(d.stats) << endl;

	cout << "\n/--------------\\\n";
	cout << "| Letter Freq  |\n";
	cout << "\\--------------/\n";

	for (char ch = 'a'; ch <= 'z'; ++ch) {
		char upper = toupper(ch);
		cout << "[" << upper << "]" << " | ";
		for (int i = 0; i < min(d.wordFreq.at(upper), 10); ++i) cout << '*';
		if (d.wordFreq.at(upper) > 10) cout << " (" << (d.wordFreq.at(upper) - 10) << ")";
		cout << endl;
	}

	for (char ch = 'a'; ch <= 'z'; ++ch) {
		cout << "[" << ch << "]" << " | ";
		for (int i = 0; i < min(d.wordFreq.at(ch), 10); ++i) cout << '*';
		if (d.wordFreq.at(ch) > 10) cout << " (" << (d.wordFreq.at(ch) - 10) << ")";
		cout << endl;
	}

	cout << "\n/--------------\\\n";
	cout << "| Dictionary   |\n";
	cout << "\\--------------/\n";
	cout << "Words in dictionary:\n";
	for (const auto &word : d.words) {
		cout << word << " ";
	}

	cout << "\n\nWord                               Frequencies:\n";
	cout << "----------------------------------------------------\n";
	vector<pair<int, WORD>> sortedWords;
	for (const auto &[word, freq] : d.wordFrequency) {
		sortedWords.push_back({freq, word});
	}

	sort(sortedWords.begin(), sortedWords.end(), [](const pair<int, WORD> &a, const pair<int, WORD> &b) {
		if (a.second.length() == b.second.length())
			return a.second < b.second;
		return a.second.length() < b.second.length();
	});

	for (const auto &[freq, word] : sortedWords) {
		cout << std::setw(35) << std::left << word << ": " << freq << '\n';
	}

	cout << "\n/--------------\\\n";
	cout << "| Histogram    |\n";
	cout << "\\--------------/\n";

	int maxFreq = 0;
	for (const auto &[freq, word] : sortedWords) {
		maxFreq = max(maxFreq, freq);
	}

	for (int level = maxFreq; level > 0; --level) {
		for (const auto &[freq, word] : sortedWords) {
			if (freq >= level)
				cout << std::setw(5) << std::right << "*";
			else
				cout << std::setw(5) << std::right << " ";
		}
		cout << endl;
	}
	cout << "------------------------------------------\n\n";

	for (auto &[freq, word] : sortedWords) {
		cout << std::left << word;
		cout << "------------";
		cout << endl;
	}
}

int main() {
	DICTION dict;
	ifstream file("data.txt");
	if (!file.is_open()) {
		cerr << "Error opening file!" << endl;
		return 1;
	}

	processText(dict, file);
	displayResults(dict);

	return 0;
}
