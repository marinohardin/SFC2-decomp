#ifndef tParsePath_h
#define tParsePath_h

#include "Tiger/tgfsys.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: tParsePath is declared here only for mGetPath; the class is not recovered.
class tParsePath
{
public:
	tParsePath();
	tPath mGetPath( tString path, tDir dir );
protected:
	// HYPOTHESIS: the string at +0x00 is compared with each path part (the parent directory
	// name); the one at +0x28 is the path separator. Their original names are not recovered.
	tString f00;
	tString f28;
	void mGetPathOrDir( tPath* path, tDir* dir, tString name, tDir base );
};

#endif
