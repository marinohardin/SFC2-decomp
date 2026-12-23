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

	SetComponent( field_0004[0], 0, 8, 0 );
	SetComponent( field_0004[1], 0, 8, 0 );
	SetComponent( field_0004[2], 0, 8, 0 );
	SetComponent( field_0004[3], 0, 8, 0 );

	return 1;
}

// MATCH-ONLY: the original expands operator== in place inside operator!= (the result is made
// and then negated), though operator== follows it; the profile inlines only what is marked so.
static inline unsigned char IsSameFormat( const tGLPixFmt& a, const tGLPixFmt& b )
{
	if ( a.field_0034 == b.field_0034 )
	{
		if ( a.field_0034 != 10 || memcmp( a.field_0004, b.field_0004, 4 * sizeof( tGLPixFmt::tComponent ) ) == 0 )
			return 1;
	}

	return 0;
}

// FUNCTION: STARFLEETOP 0x006a11a0
unsigned char tGLPixFmt::operator!=( const tGLPixFmt& other ) const
{
	return !IsSameFormat( *this, other );
}

// FUNCTION: STARFLEETOP 0x006a11f0
unsigned char tGLPixFmt::operator==( const tGLPixFmt& other ) const
{
	if ( field_0034 == other.field_0034 )
	{
		if ( field_0034 != 10 || memcmp( field_0004, other.field_0004, 4 * sizeof( tComponent ) ) == 0 )
			return 1;
	}

	return 0;
}

// FUNCTION: STARFLEETOP 0x006a1230
tGLPixFmt::ePixFmtID tGLPixFmt::mDeterminePixFmtID( unsigned long param_1, unsigned long param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 )
{
	if ( param_2 == 0 || param_3 == 0 || param_4 == 0 || param_1 == 0 )
		return (ePixFmtID)( param_1 == 8 );

	for ( int i = 0; i < 8; i++ )
	{
		const tPixFmtEntry& entry = g_00884758[i];
		if ( param_1 == entry.bpp && entry.r == param_2 && entry.g == param_3 && entry.b == param_4 && entry.a == param_5 )
			return entry.id;
	}
	return (ePixFmtID)10;
}
