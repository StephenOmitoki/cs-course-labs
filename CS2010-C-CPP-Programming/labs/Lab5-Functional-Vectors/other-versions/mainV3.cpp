/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include "dictionaryV3.h"
#include <iostream>
using namespace std;

int main() {
    DICTION d;

    get<0>(d.stats) = 0;   // letters
    get<1>(d.stats) = 0;   // words
    get<2>(d.stats) = 1;   // lines start at 1

    collectStats(d);

    buildFreqWord(d);

    printStats(d);
    printLetterHistogram(d);
    printDictionary(d);
    printWordHistogram(d);

    return 0;
}
