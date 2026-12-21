#ifndef PACKAGEH
#define PACKAGEH
#include <string.h>
typedef char *String;
class package {
private :
String src;
String dest;
public:
package( const String &s,
const String &d)
{
src = new char[strlen(s) + 1];
strcpy(src,s);
dest = new char[strlen(d) + 1];
strcpy(dest,d);
}
virtual float cost() const = 0;
String getsrc() const { return src;}
String getdest() const { return dest;}
};
#endif