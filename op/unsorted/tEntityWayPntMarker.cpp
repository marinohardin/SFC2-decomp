//	tEntityWayPntMarker.cpp: tEntityWayPntMarker, the way point marker entity.

#include "unsorted/tEntityWayPntMarker.h"

// The destructor at 0x00410b19 stores the class's vtable and jumps to tPhysicalEntity's: the
// class adds nothing to destroy, and the deleting destructor calls it out of line, so the
// original defined it out of class with an empty body.
// FUNCTION: STARFLEETOP 0x00410ada
// FUNCTION: STARFLEETOP 0x00410b19
tEntityWayPntMarker::~tEntityWayPntMarker()
{
}
