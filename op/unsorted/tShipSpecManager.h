//	tShipSpecManager.h: tShipSpecManager, the list of ship specifications.
// Evidence:  class (RTTI, vftable 0x00795854; original file unknown)

#ifndef tShipSpecManager_h
#define tShipSpecManager_h 1

#include "Source/entity/entity_physical.h"
#include "Common/Object.h"

// HYPOTHESIS: tShipSpecManager derives from tDynamicMemoryFreeList (its vftable layout is the
// base's). The one instance is the global at 0x008949a0, which 0x00407c92 constructs; other
// units declare it with classes of their own.
class tShipSpecManager : public tDynamicMemoryFreeList
{
public:
	tShipSpecManager();
	virtual ~tShipSpecManager();

	// 0x00407a31: finds a file by name in a directory next to the program's and loads the
	// specifications from it (0x0045884c passes "assets/specs" and "shiplist.txt").
	void fn_00407a31( char *dirName, char *fileName );
	// Loads a specification file; the result is the complement of the running value of field_0x18.
	long fn_004085c2( char *path );
	// 0x0040849b: reads a file into a new buffer ended with a zero; size gets the buffer's length.
	char *fn_0040849b( char *path, int *size );
	// 0x004083c7: 0x004085c2 passes its own object, which this does not use.
	char *fn_004083c7( char *dst, char *src, int size, int *remaining, char separator );

	long field_0x10;
	long field_0x14;
	// HYPOTHESIS: an owned object with a virtual destructor; the type is unknown, tObject stands in.
	tObject *field_0x18;
};

#endif	// tShipSpecManager_h
