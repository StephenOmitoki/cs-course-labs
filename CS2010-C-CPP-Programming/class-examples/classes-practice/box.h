#ifndef BOXH
#define BOXH
#include "package.h"
class box : public package { // inheritance.
private :
	float weight; //private data
public:
	box(const String &s, const String &d, float w): package(s,d), weight(w) {} //box constructor including the package class private s and d
	float cost() const;
	float getweight() const { //function to access private member function.
		return weight;
	}
};
//polymorphism:
float box::cost() const //member function defined outside of the class
{
	return weight * 2.0f;
}
#endif