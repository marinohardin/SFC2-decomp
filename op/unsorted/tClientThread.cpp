// Unit:      unsorted/tClientThread.cpp
// Functions: 0x0051d969 to 0x0051d97a, 4 in op/UNITS.tsv

#include "Tiger/tgthread.h"

// Slot 3, a body the linker folded with others; it lies beside tSndMgr_Miles's functions.
// FUNCTION: STARFLEETOP 0x0050ed76
bool tClientThread::mUnknown_0c( void )
{
	return field_04;
}

// The destructor (0x0051d969) and the deleting destructor (0x0051d97a) are claimed in
// tAICalculation_0051D919.cpp, whose constructor's unwind table refers to them.
// FUNCTION: STARFLEETOP 0x0051d970
void tClientThread::mUnknown_04( void )
{

	field_04 = false;
}

// FUNCTION: STARFLEETOP 0x0051d975
void tClientThread::mUnknown_08( void )
{

	field_04 = true;
}
