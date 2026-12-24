#include "unsorted/tShip.h"

// The compiler's implicit copy constructor.
// FUNCTION: STARFLEETOP 0x004281ac ??0tOfficer@@QAE@ABV0@@Z

// MATCH-ONLY: never called; makes VC6 emit the copy constructor above.
void fn_004281ac_use( const tOfficer& source )
{
	throw source;
}

// MATCH-ONLY: the destructor (0x00428227) is not claimed; only its scalar deleting destructor is exact.
// FUNCTION: STARFLEETOP 0x0042823d
tOfficer::~tOfficer()
{
}
