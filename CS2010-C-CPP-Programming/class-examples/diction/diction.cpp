#include "diction.hpp"

FREQ_WORD_LIST::iterator findIt( DICTION &d, WORD w) {
	for (auto i = d.freqWord.begin(); i != d.freqWord.end(); i++ ) {
		if (w == i->second) return i;
	}
	return d.freqWord.end();
}


WORD getNextWord(DICTION &d) {
	WORD w;
	char ch;
	bool inWord = false;

	std::cin.get(ch);
	while( !std::cin.eof() )
	{
//                std::cout << "<" << int(ch) <<">";
		std::get<0>(d.stats)++; // 0 =letters 1 = words 2=lines
		if ( ch  == '\n') std::get<2>(d.stats)++;
		if ( isalpha(ch) )     // function test is ch  is A-Z, a-z
		{
			d.charFreq[ch]++;
			w.push_back(ch);
			inWord = true;
		}
		else if (inWord) return w;
		std::cin.get(ch);

	}
	return w;
}

void buildDictionary(DICTION &d) {
// populate char freq map
	for( auto ch='a'; ch <='z'; ch++)
		d.charFreq[ch] = d.charFreq['A' + (ch -'a')] =0;

	WORD w = getNextWord(d);
	while (!w.empty()) {
		std::get<1>(d.stats)++;
		d.words.emplace(w);
		d.longWord.push(w);
		auto t = findIt(d, w);
		if (t == d.freqWord.end()) d.freqWord.insert(std::pair{1, w});
		else {
			int count = t->first;
			count++;
			d.freqWord.insert(std::pair{count, w});
			d.freqWord.erase(t);
		}
		w = getNextWord(d);
	}
}

void showStats(DICTION &d) {
	std::cout << "      DICTIONARY STATS  \n\nWords in dictionary :";
	for (auto e : d.words) {
		std::cout << e << ' ';
	}
	std::cout << "\n\nNumber of chars   :" << std::get<0>(d.stats) << std::endl;
	std::cout << "Number of words   :" << std::get<1>(d.stats) << std::endl;
	std::cout << "Number of lines   :" << std::get<2>(d.stats) << std::endl;
	drawHistograms(d);
	std::cout <<"\nLongest Word is : " << d.longWord.top() << '\n';
}

void drawHistograms(DICTION &d) {

	const int LWLEN = d.longWord.top().size();
	const int EXTRA = LWLEN + 2;


	for (const auto& [key, value] : d.charFreq) {
		std::cout << '[' << key << "] | ";
		std::cout << ( (value <= 10) ? (std::string(value,'*')): (std::string(10,'*') + " (" + std::to_string(value-10) + ")")) ;
		std::cout << "\n";
	}

	auto mostFreq = d.freqWord.rbegin()->first;
	std::map<std::string,int> tmp;

	for (auto [f,w] : d.freqWord )
		tmp[w] = f;
//
// Draw bars
//
	for (auto s=mostFreq; s > 0; s--) {
		std::cout << std::string(EXTRA,' ');
		for (auto [w,f] : tmp)
			std::cout << ( (f >= s)? '*':' ');
		std::cout << std::endl;
	}

	for (auto s=1; s <=mostFreq; s++) {
		std::cout << std::string(EXTRA, ' ');
		for (auto [w,f]: tmp)
			std::cout <<((f >= s)? '*' : ' ');
		std::cout << std::endl;
	}
//
// draw hypenated line and carat (^) line
//
	std::cout << std::string(EXTRA + tmp.size(),'-')<< std::endl
	          << std::string(EXTRA,' ')
	          << std::string(tmp.size(),'^') << std::endl ;
//
// Draw bottom part of vertical histogram. Words + dashes + vertical bars
//
	int i = 0;
	for (auto [w,f] : tmp)
		std::cout << w << std::string(EXTRA - w.size()+ i,'-') << '/' << std::string(tmp.size() - (++i),'|') << std::endl;
}
