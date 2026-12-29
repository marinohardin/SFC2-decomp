// Unit:      unsorted/tNativeThread.cpp
// Functions: 0x006412f0 to 0x00641300, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgthread.h"

// MATCH-ONLY: never called; it makes VC6 emit the vftable and with it the deleting destructor
// claimed in the header; not a function of the original.
#pragma inline_depth( 0 )
void fn_00641300_use( tNativeThread* p )
{
	p->tNativeThread::~tNativeThread();
}
#pragma inline_depth()
