//	fn_00671000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tNotifiee.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the second argument is not used; the body passes only the first to each tNotifiee.
// FUNCTION: STARFLEETOP 0x006712c0
void tNotifier::fn_006712c0( long arg1, long arg2 )
{
	for( std::set<tNotifiee *>::iterator it = m04.begin(); it != m04.end(); ++it )
		(*it)->vfunction1( arg1 );
}
