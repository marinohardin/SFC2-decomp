// Unit:      unsorted/twQueueName.cpp
// Functions: 0x00635310 to 0x00635310, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <windows.h>
#include "unsorted/twIORequest.h"

// FUNCTION: STARFLEETOP 0x00635310
inline twQueueName::twQueueName( const twQueueName &other )
{
	f_00 = other.f_00;
}

// MATCH-ONLY: the constructor above is inline, as the copy in Tiger/twfsys.cpp is; with expansion off, a copy
// makes this unit emit it. Not a function of the original.
#pragma inline_depth( 0 )
void fn_emit_00635310( const twQueueName &name )
{
	twQueueName copy( name );
}
#pragma inline_depth()
