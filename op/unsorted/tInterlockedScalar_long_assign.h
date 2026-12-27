//	tInterlockedScalar_long_assign.h: the <long> assignment of Thread.h's tInterlockedScalar.
// Evidence:  the calls of tResourceGuard::tGuard and of OnValChanged at 0x007219f0
#if !defined( tInterlockedScalar_long_assign_h )
#define tInterlockedScalar_long_assign_h 1

#include "Common/Thread/Thread.h"

// MATCH-ONLY: Thread.h's assignment, which the original expands for a long in the object
// directory; unsorted/fn_00721000.cpp emits the copy at this address.
// FUNCTION: STARFLEETOP 0x007219f0
template<> inline long tInterlockedScalar<long>::operator=( long value )
{
	tResourceGuard::tGuard guard( fResourceGuard );

	return( SetVal( value ) );
}

#endif
