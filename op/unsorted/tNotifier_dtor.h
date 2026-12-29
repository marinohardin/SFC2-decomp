//	tNotifier_dtor.h: ~tNotifier, library code (/O2) whose deleting destructor is game code (/O1).
// MATCH-ONLY: the body is seen by unsorted/tNotifier_006711B0.cpp alone, which sets the switch;
// unsorted/tNotifier.cpp emits the deleting destructor, which calls it.

#ifndef tNotifier_dtor_h
#define tNotifier_dtor_h 1

#include "unsorted/tValueBase.h"

#ifdef TNOTIFIER_DESTRUCTOR_IN_UNIT
#include "unsorted/tNotifiee.h"
#include "unsorted/tListIterator_004cf9b3.h"

// Tells every notifiee, then has each forget this notifier.
// MATCH-ONLY: the iterator is advanced by the copy at 0x00450ce5.
// FUNCTION: STARFLEETOP 0x004365f6
// FUNCTION: STARFLEETOP 0x006711c0
tNotifier::~tNotifier()
{
	fn_006712c0( 2, 0 );
	for( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); ( (tListIterator_004cf9b3 *)&it )->fn_00450ce5() )
	{
		tNotifiee *notifiee = *it;
		notifiee->field_0x4 = 0;
	}
}
#endif

#endif	// tNotifier_dtor_h
