// Unit:      unsorted/fn_006205E0.cpp
// Functions: 0x006205e0 to 0x00620940, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's is the template's, inline in the class like tQueue's node's; it is
// specialised here, as VC6 does not expand the template's when it is defined outside the class.
inline tQueueList<tVolume>::tQueueListObj::~tQueueListObj()
{
	delete fItem;
}

// HYPOTHESIS: the original's add is the template's, as the path list's in unsorted/twVolume_00620DD0.cpp;
// it is specialised here like the queues' push.
// FUNCTION: STARFLEETOP 0x006205e0
void tQueueList<tVolume>::add( tVolume item )
{
	tQueueListObj	*node = new tQueueListObj( item );

	if ( fHead == 0 )
		fHead = fTail = node;
	else
	{
		fTail->fNext = node;
		fTail = node;
	}
}

// MATCH-ONLY: makes this unit emit the nodes' deleting destructors, claimed below as the compiler
// writes them; what made the original's copies is not recovered. Not a function of the original.
void fn_emit_iterator_node_dtors( tVolIterator &volumes, tDirIterator &dirs, tPathIterator &paths,
	tVolume &volume )
{
	new tQueue<tVolIterator>::tQueueObj( volumes );
	new tQueue<tDirIterator>::tQueueObj( dirs );
	new tQueue<tPathIterator>::tQueueObj( paths );
	new tQueueList<tVolume>::tQueueListObj( volume );
}

// MATCH-ONLY: makes this unit emit the lists' deleting destructors, claimed below as the compiler
// writes them; what made the original's copies is not recovered. Not a function of the original.
void fn_emit_list_dtors()
{
	new tQueueList<tVolume>;
	new tQueueList<tDir>;
	new tQueueList<tPath>;
}

// The deleting destructors of the iterator queues, the lists and the nodes of both. ~tQueue is
// expanded in them, so no source line leads to them.
// FUNCTION: STARFLEETOP 0x006206a0 ??_GtQueueObj@?$tQueue@VtVolIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006206d0 ??_G?$tQueue@VtDirIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006207e0 ??_GtQueueObj@?$tQueue@VtDirIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620810 ??_G?$tQueue@VtPathIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620860 ??_GtQueueObj@?$tQueue@VtPathIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620890 ??_G?$tQueueList@VtVolume@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006208d0 ??_GtQueueListObj@?$tQueueList@VtVolume@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620900 ??_G?$tQueueList@VtDir@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620940 ??_G?$tQueueList@VtPath@@@@UAEPAXI@Z

// MATCH-ONLY: never called; constructing the queues makes VC6 emit the functions above.
void fn_006206d0_use()
{
	new tQueue<tDirIterator>;
	new tQueue<tPathIterator>;
}
