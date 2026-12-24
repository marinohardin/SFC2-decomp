// Unit:      unsorted/tActionBase.cpp
// Functions: 0x004bf5ef to 0x004bf654, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tActionBase.h"

// MATCH-ONLY: the original expands tNotifier's constructor here (unsorted/tValueBase.h).
inline tNotifier::tNotifier()
{
}

// FUNCTION: STARFLEETOP 0x004bf5ef
tActionBase::tActionBase()
	: m18( 0 )
{
}

// HYPOTHESIS: the member at +0x1c is the callback, called with the sender and +0x20 or +0x24.
// FUNCTION: STARFLEETOP 0x004bf639
int tEventAction::vfunction2( void *sender, long code )
{
	if ( code > 1 )
		return ( (int (*)( void *, long ))m1c )( sender, m24 );
	return ( (int (*)( void *, long ))m1c )( sender, m20 );
}

// FUNCTION: STARFLEETOP 0x004bf61d
// FUNCTION: STARFLEETOP 0x004bf654
tActionBase::~tActionBase()
{
}
