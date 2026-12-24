//	c_00c690d0_Object.h: the object that finds a tObjBase by its id.
//	Moved from unsorted/fn_004BD43E.cpp so unsorted/fn_004BE000.cpp can read it.

#ifndef c_00c690d0_Object_h
#define c_00c690d0_Object_h 1

#include "unsorted/tObjBase.h"

// HYPOTHESIS: the object at 0x00c690d0; 0x00674750 returns the object of an id.
class c_00c690d0_Object
{
public:
	tObjBase *fn_00674750( int id );
	void fn_00674250( int id );	// HYPOTHESIS: makes the object of an id
	tObjBase *fn_00674780( int id );	// HYPOTHESIS: the same search among the groups
};

#endif	// c_00c690d0_Object_h
