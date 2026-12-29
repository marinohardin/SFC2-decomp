#include "unsorted/t3DVisual.h"

// FUNCTION: STARFLEETOP 0x0042f37e
int t3DVisual::vfunction4()
{
	if (m04 > 0) {
		if (--m04 != 0) {
			return m04;
		}
		delete this;
	}
	return 0;
}

#include <string.h>
#include "unsorted/t3DVisual_Sun.h"

class tObject_00413a8d_arg;
// HYPOTHESIS: 0x004304e4 passes on the visual 0x0042f51a returns in EAX, and 0x0042f39a returns
// it; its exact definition is declared void, so this path writes no return statement.
void fn_004304e4( int param_1 );

// FUNCTION: STARFLEETOP 0x0042f39a
tObject_00413a8d_arg *fn_0042f39a( const char *aName )
{
	if ( stricmp( aName, "yellowsun" ) == 0 )
		return (tObject_00413a8d_arg *)new t3DVisual_Sun;
	fn_004304e4( (int)aName );
}
