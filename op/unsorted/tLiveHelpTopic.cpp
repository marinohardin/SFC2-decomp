// Unit:      unsorted/tLiveHelpTopic.cpp
// Functions: 0x00604ee5 to 0x00604eef, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Callback.h"

// The class is in unsorted/tLiveHelpTopic.h; empty lines keep the line numbers.
#include "unsorted/tLiveHelpTopic.h"














// FUNCTION: STARFLEETOP 0x00604ee5
void tLiveHelpTopic::fn_00604ee5( tCallback<long>* callback )
{
	m24 = callback;
}

// FUNCTION: STARFLEETOP 0x00604eef
void tLiveHelpTopic::fn_00604eef( void )
{
	m24->Callback( m28 );
}
