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
	// HYPOTHESIS: loads a specification file and returns how many it holds.
	long fn_004085c2( char *path );

	long field_0x10;
	long field_0x14;
	// HYPOTHESIS: an owned object with a virtual destructor; the type is unknown, tObject stands in.
	tObject *field_0x18;
};

#endif	// tShipSpecManager_h
