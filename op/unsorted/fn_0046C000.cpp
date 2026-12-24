// Unit:      unsorted/fn_0046C000.cpp
// Functions: 0x0046c055 to 0x0046c34f, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/tSurface.h"

// HYPOTHESIS: a member of the class of 0x0046b6ac: it calls 0x0046bf4d on the same object, then
// draws a cross at the point held at 0x2c.
// FUNCTION: STARFLEETOP 0x0046c055
void fn_0046b6ac_Object::fn_0046c055( tSurface* surface, const tRect* clip, int param3 )
{
	fn_0046bf4d( surface, clip, param3 );
	surface->fn_006757f0( 0x7c00, m2c - 2, m30 - 2, m2c + 2, m30 + 2, 3, clip );
	surface->fn_006757f0( 0x7c00, m2c + 2, m30 - 2, m2c - 2, m30 + 2, 3, clip );
}

// HYPOTHESIS: the class is taken from the unit's neighbour above; it moves the value at 0x4c by
// delta within 0 and the limit at 0x50, and says whether it reached either end.
// FUNCTION: STARFLEETOP 0x0046c167
bool fn_0046b6ac_Object::fn_0046c167( int delta )
{
	m4c += delta;
	if ( m4c <= 0 )
		m4c = 0;
	else if ( m4c >= m50 )
		m4c = m50;
	else
		return false;
	return true;
}

// HYPOTHESIS: the owner is unknown; four 16-bit values compared in order.
class fn_0046c31b_owner {
public:
	int fn_0046c31b( const fn_0046c31b_owner& other ) const;
	unsigned short m00;
	unsigned short m02;
	unsigned short m04;
	unsigned short m06;
};

// FUNCTION: STARFLEETOP 0x0046c31b
int fn_0046c31b_owner::fn_0046c31b( const fn_0046c31b_owner& other ) const
{
	return m00 == other.m00 && m02 == other.m02 && m04 == other.m04 && m06 == other.m06;
}
