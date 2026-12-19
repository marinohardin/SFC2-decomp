// Unit:      unsorted/tThreadEvent.cpp
// Functions: 0x0070e530 to 0x0070e550, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/ThreadEvent.h"

extern "C" __declspec(dllimport) int __stdcall SetEvent( void* );
extern "C" __declspec(dllimport) int __stdcall ResetEvent( void* );

// FUNCTION: STARFLEETOP 0x0070e530
void tThreadEvent::Signal()
{
	if( fUse )
	{
		SetEvent( fHandleToEvent );
	}
}

// FUNCTION: STARFLEETOP 0x0070e550
void tThreadEvent::Reset()
{
	if( fUse )
	{
		ResetEvent( fHandleToEvent );
	}
}
