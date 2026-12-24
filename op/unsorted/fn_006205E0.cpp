// Unit:      unsorted/fn_006205E0.cpp
// Functions: 0x006205e0 to 0x00620940, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// The template's destructor, which unsorted/tQueue.h leaves to the units that expand it.
template <class tType>
inline tQueue<tType>::~tQueue()
{
	while ( f_04 )
		pop();
}

// The deleting destructors of the iterator queues. ~tQueue is expanded in them, so no source line
// leads to them.
// FUNCTION: STARFLEETOP 0x006206d0 ??_G?$tQueue@VtDirIterator@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00620810 ??_G?$tQueue@VtPathIterator@@@@UAEPAXI@Z

// MATCH-ONLY: never called; constructing the queues makes VC6 emit the functions above.
void fn_006206d0_use()
{
	new tQueue<tDirIterator>;
	new tQueue<tPathIterator>;
}
