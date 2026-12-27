#include "unsorted/tValueBase.h"
#include "unsorted/tNotifier_dtor.h"	// the deleting destructor, 0x004365f6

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
