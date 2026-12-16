// Unit:      unsorted/tClientThread.cpp
// Functions: 0x0051d969 to 0x0051d97a, 4 in op/UNITS.tsv

#include "Tiger/tgthread.h"

// FUNCTION: STARFLEETOP 0x0051d97a
// FUNCTION: STARFLEETOP 0x0051d969
tClientThread::~tClientThread( void )
{
}

// FUNCTION: STARFLEETOP 0x0051d970
void tClientThread::mUnknown_04( void )
{
	// HYPOTHESIS: the byte at +4 belongs to a derived class; the base declares no member for it.
	*( (char*)this + 4 ) = 0;
}

// FUNCTION: STARFLEETOP 0x0051d975
void tClientThread::mUnknown_08( void )
{
	// HYPOTHESIS: the byte at +4 belongs to a derived class; the base declares no member for it.
	*( (char*)this + 4 ) = 1;
}
