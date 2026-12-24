// Unit:      unsorted/fn_006203C0.cpp
// Functions: 0x006203c0 to 0x00620550, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// MATCH-ONLY: makes this unit emit the queue nodes' deleting destructors, claimed below as the
// compiler writes them; what made the original's copies is not recovered. Not a function of the
// original.
void fn_emit_tQueueObj_dtors( tVolume &volume, tDir &dir )
{
	new tQueue<tVolume>::tQueueObj( volume );
	new tQueue<tDir>::tQueueObj( dir );
}

// FUNCTION: STARFLEETOP 0x00620410 ??_GtQueueObj@?$tQueue@VtVolume@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620490 ??_GtQueueObj@?$tQueue@VtDir@@@@UAEPAXI@Z
// The template's destructor, which unsorted/tQueue.h leaves to the units that expand it.
template <class tType>
inline tQueue<tType>::~tQueue()
{
	while ( f_04 )
		pop();
}

// The deleting destructors of the cookie queues. ~tQueue is expanded in them, so no source line
// leads to them.
// FUNCTION: STARFLEETOP 0x006203c0 ??_G?$tQueue@VtVolume@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620440 ??_G?$tQueue@VtDir@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006204c0 ??_G?$tQueue@VtPath@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620550 ??_G?$tQueue@VtVolIterator@@@@UAEPAXI@Z

// MATCH-ONLY: never called; constructing the queues makes VC6 emit the functions above.
void fn_006203c0_use()
{
	new tQueue<tVolume>;
	new tQueue<tDir>;
	new tQueue<tPath>;
	new tQueue<tVolIterator>;
}
