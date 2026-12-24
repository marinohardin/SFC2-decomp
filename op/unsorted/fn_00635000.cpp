//	Functions of the page at 0x00635000 with no unit evidence.

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tFSSession.h"
#include "unsorted/twIORequest.h"

// FUNCTION: STARFLEETOP 0x00635050
tgDir::tgDir( const tString &name, tVolume volume, tDir parent )
{
	f_04 = volume;
	f_14 = parent;
	f_24 = name;
}

// FUNCTION: STARFLEETOP 0x00635110
twPath::twPath( const tString &name, tDir dir ): tgPath( name, dir )
{
	mMakeFullPath();
	f_54 = f_14 + f_7c;
	f_a4 = INVALID_HANDLE_VALUE;
	f_a8 = 0;
}

// FUNCTION: STARFLEETOP 0x006351e0
tgPath::tgPath( const tString &name, tDir dir )
{
	f_04 = dir;
	f_14 = name;
}

// HYPOTHESIS: specialised like tQueue<tPathIterator>'s destructor in unsorted/fn_00620000.cpp.
// It is inline, as the definition Tiger/twfsys.cpp gives the template, so that both copies are of
// one kind.
// FUNCTION: STARFLEETOP 0x00635290
template<>
inline tQueue<twIORequest>::~tQueue()
{
	while ( f_04 )
		pop();
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
#pragma inline_depth( 0 )
void fn_00635290_use( tQueue<twIORequest> *queue )
{
	queue->tQueue<twIORequest>::~tQueue();
}
#pragma inline_depth()
