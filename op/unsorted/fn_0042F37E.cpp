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
int fn_004304e4( int param_1 );

// FUNCTION: STARFLEETOP 0x0042f39a
tObject_00413a8d_arg *fn_0042f39a( const char *aName )
{
	if ( stricmp( aName, "yellowsun" ) == 0 )
		return (tObject_00413a8d_arg *)new t3DVisual_Sun;
	return (tObject_00413a8d_arg *)fn_004304e4( (int)aName );
}
