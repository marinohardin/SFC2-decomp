// Unit:      unsorted/fn_006FDFE0.cpp
// Functions: 0x006fdfe0 to 0x006fe020, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tStatTracker.h"

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006fdfe0
template<> inline std::auto_ptr<tStatTracker>::~auto_ptr()
{
	if( _Owns )
		delete _Ptr;
}

// MATCH-ONLY: exists only to make this unit emit the destructor above out of line; not a function
// of the original.
#pragma inline_depth( 0 )
void fn_emit_006fdfe0( std::auto_ptr<tStatTracker>* pointer )
{
	pointer->~auto_ptr();
}
#pragma inline_depth()

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006fe020
void fn_006fe020()
{
	atexit( fn_004bd431 );
}
