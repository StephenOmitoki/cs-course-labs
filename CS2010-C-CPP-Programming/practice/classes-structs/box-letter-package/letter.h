#ifndef LETTERH
#define LETTERH
#include "package.h"
class letter : public package {
private :
int npages;
public:
letter(const String &s, const String &d, int np)
: package(s,d), npages(np) {}
float cost() const;
int getnpages() const { return npages; }
};
float letter::cost() const
{ return npages * 4.0f; }
#endif
