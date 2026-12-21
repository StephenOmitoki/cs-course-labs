#ifndef LETTERH
#define LETTERH
#include "package.h"
class letter : public package { //inheritance
private :
	int npages;
public:
	letter(const String &s, const String &d, int np)	: package(s,d), npages(np) {} //letter constructor including the package class private s and d
	float cost() const;
	int getnpages() const { //function to access private data
		return npages;
	}
};
//polymorphism: 
float letter::cost() const //member function defined outside of the class
{
	return npages * 4.0f;
}
#endif