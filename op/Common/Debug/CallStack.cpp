// Unit:      Common/Debug/CallStack.cpp
// Functions: 0x007111f0 to 0x007120a0, 12 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Thread.h"

// FUNCTION: STARFLEETOP 0x00711450
tCallStack::tCallStack( bool recordCurStack )
	: fCallStackSize( 0 )
{
	if( recordCurStack )
		BuildCallStack();
}

// FUNCTION: STARFLEETOP 0x007114d0
// FUNCTION: STARFLEETOP 0x007114f0
tCallStack::~tCallStack()
{
}
