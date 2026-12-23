#include "unsorted/tTeamSlot.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: the original's destructor is the implicit one, which stores no vtable pointer first.
// FUNCTION: STARFLEETOP 0x0053e063
// FUNCTION: STARFLEETOP 0x0053d944
tTeamSlot::~tTeamSlot()
{
}

// MATCH-ONLY: never called; it makes VC6 emit the implicit copy constructor out of line.
tTeamSlot* fn_0053dfdd_use( const tTeamSlot& source )
{
	return new tTeamSlot( source );
}

// FUNCTION: STARFLEETOP 0x0053dfdd ??0tTeamSlot@@QAE@ABV0@@Z

// FUNCTION: STARFLEETOP 0x00540c76
tTeamSlot::tTeamSlot()
{
}
