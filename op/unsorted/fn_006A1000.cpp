#include <string.h>

#include "unsorted/tGLPixFmt.h"

// MATCH-ONLY: the original inlined a component setter here; it has no symbol of its own, and
// with the stores written out VC6 moves the id's store after the components'.
static inline void SetComponent( tGLPixFmt::tComponent& component, unsigned long a, unsigned long b, unsigned long c )
{
	component.field_0000 = a;
	component.field_0004 = b;
	component.field_0008 = c;
}

// FUNCTION: STARFLEETOP 0x006a1160
unsigned char tGLPixFmt::mSetFormatPAL8()
{
	field_0034 = (ePixFmtID)1;
	field_0038 = 8;

	SetComponent( field_0004, 0, 8, 0 );
	SetComponent( field_0010, 0, 8, 0 );
	SetComponent( field_001c, 0, 8, 0 );
	SetComponent( field_0028, 0, 8, 0 );

	return 1;
}

// FUNCTION: STARFLEETOP 0x006a11f0
unsigned char tGLPixFmt::operator==( const tGLPixFmt& other ) const
{
	if ( field_0034 == other.field_0034 )
	{
		if ( field_0034 != 10 || memcmp( &field_0004, &other.field_0004, 4 * sizeof( tComponent ) ) == 0 )
			return 1;
	}

	return 0;
}
