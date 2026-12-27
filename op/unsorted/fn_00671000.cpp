//	fn_00671000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/fn_00671900_tree.h"
#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the second argument is not used; the body passes only the first to each tNotifiee.
// FUNCTION: STARFLEETOP 0x006712c0
void tNotifier::fn_006712c0( long arg1, long arg2 )
{
	for( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); ++it )
		(*it)->vfunction1( arg1 );
}

// Adds the notifiee to the set and tells it at once.
// MATCH-ONLY: the set is reached through the tree whose _Insert (0x00671ee0) the original shares.
// FUNCTION: STARFLEETOP 0x00671300
void tNotifier::fn_00671300( tNotifiee *aNotifiee )
{
	aNotifiee->field_0x4 = this;
	( (fn_00671900_tree *)&m04 )->insertValue( *(const fn_00671900_tree::value_type *)&aNotifiee );
	aNotifiee->vfunction1( 1 );
}
