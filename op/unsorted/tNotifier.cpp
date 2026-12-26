#include "unsorted/tValueBase.h"
#include "unsorted/tNotifiee.h"

#include <new>

// MATCH-ONLY: inline, as in the original (unsorted/tValueBase.h) and in unsorted/fn_00607B42.cpp; the
// function below makes this unit emit the copy.
// FUNCTION: STARFLEETOP 0x004365cd
inline tNotifier::tNotifier()
{
}

// MATCH-ONLY: never called. Not a function of the original.
#pragma inline_depth( 0 )
void fn_004365cd_use( void *where )
{
	new ( where ) tNotifier;
}
#pragma inline_depth()

// HYPOTHESIS: the original's destructor (0x006711c0) is library code (/O2), where this body is
// exact; it is defined here because the deleting destructor (0x004365f6) is game code (/O1).
// FUNCTION: STARFLEETOP 0x004365f6
// FUNCTION: STARFLEETOP 0x006711c0
tNotifier::~tNotifier()
{
	fn_006712c0( 2, 0 );
	for ( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); it++ )
	{
		tNotifiee *notifiee = *it;
		notifiee->field_0x4 = 0;
	}
}
