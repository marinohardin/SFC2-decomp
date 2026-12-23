//	Functions of the page at 0x00620000 with no unit evidence.

#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"

// HYPOTHESIS: the original's destructor is the template's, in unsorted/tQueue.h; this one is
// specialised like the other cookie queues' in unsorted/fn_0061F000.cpp.
// HYPOTHESIS: the original's deleting destructor at 0x006206d0 has this body expanded, so the
// definition was also open to inlining there; here it calls the destructor instead.
// FUNCTION: STARFLEETOP 0x006206d0
// FUNCTION: STARFLEETOP 0x006200c0
tQueue<tDirIterator>::~tQueue()
{
	while ( f_04 )
		pop();
}

// HYPOTHESIS: specialised like tQueue<tDirIterator>'s above; as there, the original's deleting
// destructor has this body expanded and the rebuilt one calls it.
// FUNCTION: STARFLEETOP 0x00620810
// FUNCTION: STARFLEETOP 0x006201c0
tQueue<tPathIterator>::~tQueue()
{
	while ( f_04 )
		pop();
}
