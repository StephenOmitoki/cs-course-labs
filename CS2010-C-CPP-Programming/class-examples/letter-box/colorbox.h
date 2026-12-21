#ifndef COLORBOXH
#define COLORBOXH
#include "box.h"

class colorbox : public box {
private :
  int  colour;
public:
 colorbox(const String s, const String d, float w,int c)  : box(s,d,w), colour(c) {}
 float cost() const;
 float getcolor() const { return colour; }
};
float colorbox::cost() const
{ return getweight() * colour; }
#endif