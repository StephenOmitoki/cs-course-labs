ifndef BOXH
#define BOXH
#include "package.h"
class box : public package {
private :
float weight;
public:
box(const String &s, const String &d, float w)
: package(s,d), weight(w) {}
float cost() const;
float getweight() const { return weight; }
};
float box::cost() const
{ return weight * 2.0f; }
#endif