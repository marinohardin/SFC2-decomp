// Unit:      unsorted/fn_00688000.cpp
// Functions: 0x00688240 to 0x00688630, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tScrollBox.h"

// FUNCTION: STARFLEETOP 0x00688270
void tScrollNotifier::fn_00688270( short x, short y, bool param_3 )
{
	if ( m24 )
		return;

	int width = m20.x;
	int height = m20.y;
	if ( m1c.x + x < width )
		x = width - get_m1c().x;
	if ( m1c.y + y < height )
		y = height - get_m1c().y;
	if ( x > 0 )
		x = 0;
	if ( y > 0 )
		y = 0;

	int dx = x - m18;
	int dy = y - m1a;
	if ( dx || dy )
	{
		*(tPoint *)&m18 = tPoint( x, y );	// MATCH-ONLY: m18 and m1a are set as one point
		m24 = true;
		fn_006712c0( 3, 0 );
		if ( m28 )
		{
			m28->fn_00688470( dx, dy );
			if ( !param_3 )
				m28->fn_00688630();
		}
		m24 = false;
	}
}

// FUNCTION: STARFLEETOP 0x006883a0
void tScrollRange::vfunction2( long param_1 )
{
	long old = m18;
	tMinMaxInt::vfunction2( param_1 );
	if ( old != m18 && m28 )
		m28->fn_006884a0();
}
