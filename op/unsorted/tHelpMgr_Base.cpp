// Unit:      unsorted/tHelpMgr_Base.cpp
// Evidence:  class (RTTI); original file unknown

#include "unsorted/tHelpMgr_SFC.h"

// The constructor of tHelpMgr_SFC, with the base's inlined; the symbol table lists it as
// tHelpMgr_Base's destructor.
// FUNCTION: STARFLEETOP 0x004c4ce6
tHelpMgr_SFC::tHelpMgr_SFC()
	: m20(0)
{
	m08 = 0;
	m0c = 0;
	m10 = 0;
	m14 = 0;
	m18 = 0;
	m04 = 1;
}

// The deleting destructor (0x004c4d57) stores the vtable itself, so the original destructor
// was inline; it stays unclaimed until the use that emitted the copy below is written.
// FUNCTION: STARFLEETOP 0x004c4d50
tHelpMgr_Base::~tHelpMgr_Base()
{
}
