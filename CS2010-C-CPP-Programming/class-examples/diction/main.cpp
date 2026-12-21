#include "diction.hpp"

int main()
{
    DICTION d{{0,0,0}};
    buildDictionary(d);
    showStats(d);
    return 0;
}
