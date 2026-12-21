#ifndef PACKAGEH
#define PACKAGEH
#include <string.h>

using  String = char *;

class package {
private :
 String src;
 String dest;
public:
package ( const String s = "beta",
          const String d = "gamma")
   {
     src = new char[strlen(s) + 1];
     strcpy(src,s);
     dest = new char[strlen(d) + 1];
     strcpy(dest,d);
   }
 virtual float cost() const = 0;
 // virtual float cost() const { return -1; }
//  float cost() const { return -1; }
  String getsrc() const { return src;}
  String getdest() const { return dest;}
};
#endif