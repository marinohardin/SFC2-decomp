//	tEntityWayPntMarker.cpp: tEntityWayPntMarker, the way point marker entity.

#include "unsorted/tEntityWayPntMarker.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00410af6
void tEntityWayPntMarker::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (g_008e1060.fn_004235fa(fID))
		tPhysicalEntity::vfunction4(aObject);
}

// The destructor at 0x00410b19 stores the class's vtable and jumps to tPhysicalEntity's: the
// class adds nothing to destroy, and the deleting destructor calls it out of line, so the
// original defined it out of class with an empty body.
// FUNCTION: STARFLEETOP 0x00410ada
// FUNCTION: STARFLEETOP 0x00410b19
tEntityWayPntMarker::~tEntityWayPntMarker()
{
}

// FUNCTION: STARFLEETOP 0x0043fa4a
int tEntityWayPntMarker::vfunction18()
{
	return 4;
}
