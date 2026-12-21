#ifndef PACKAGEH
#define PACKAGEH
#include <string.h>
typedef char *String;
class package { //base class/ parent class.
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
	//pure virtual functions, functions must be declared and defined in children class.
	//it is a pure virtual function because it does not allow for instance of the package class.
	virtual float cost() const = 0;
	String getsrc() const {  //function to access private data
		return src;
	}
	String getdest() const { //function to access private data
		return dest;
	}
};
#endif
