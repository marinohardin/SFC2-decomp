#include "unsorted/tTeamSlot.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

// The destructor is the implicit one; the vftable the constructor stores makes VC6 emit it and
// its deleting destructor here.
// FUNCTION: STARFLEETOP 0x0053d944 ??1tTeamSlot@@UAE@XZ

// MATCH-ONLY: never called; it makes VC6 emit the implicit copy constructor out of line.
tTeamSlot* fn_0053dfdd_use( const tTeamSlot& source )
{
	return new tTeamSlot( source );
}

// FUNCTION: STARFLEETOP 0x0053dfdd ??0tTeamSlot@@QAE@ABV0@@Z

// FUNCTION: STARFLEETOP 0x0053e063 ??_GtTeamSlot@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00540c76
tTeamSlot::tTeamSlot()
{
}
