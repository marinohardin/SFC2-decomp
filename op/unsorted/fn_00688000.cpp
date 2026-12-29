// Unit:      unsorted/fn_00688000.cpp
// Functions: 0x00688240 to 0x00688630, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tScrollBox.h"

// FUNCTION: STARFLEETOP 0x00688240
void tScrollNotifier::fn_00688240()
{
	m28 = 0;
	m20 = *(tPoint *)&m18 = m1c = tPoint( 0, 0 );	// MATCH-ONLY: m18 and m1a are set as one point
	m24 = false;
}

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

// FUNCTION: STARFLEETOP 0x00688350
void tScrollNotifier::fn_00688350( short x, short y, short width, short height )
{
	if ( m24 )
		return;

	m18 = x;
	m1a = y;
	m1c.x = width;
	m1c.y = height;
	m24 = true;
	fn_006712c0( 3, 0 );
	m24 = false;
}

// FUNCTION: STARFLEETOP 0x006883a0
void tScrollRange::vfunction2( long param_1 )
{
	long old = m18;
	tMinMaxInt::vfunction2( param_1 );
	if ( old != m18 && m28 )
		m28->fn_006884a0();
}

// FUNCTION: STARFLEETOP 0x006883d0
void tScrollRange::fn_006883d0( long param_1 )
{
	tMinMaxInt::vfunction2( param_1 );
}

// FUNCTION: STARFLEETOP 0x006883e0
void tScrollBox::fn_006883e0( short x, short y )
{
	field_10C.fn_00688270( x, y, true );
	fn_00688630();
}

// FUNCTION: STARFLEETOP 0x00688410
void tScrollBox::fn_00688410( short x, short y, short width, short height )
{
	field_10C.fn_00688350( x, y, width, height );
	fn_00688630();
}

// FUNCTION: STARFLEETOP 0x00688440
void tScrollBox::fn_00688440( short dx, short dy )
{
	fn_006883e0( field_10C.m18 - dx, field_10C.m1a - dy );
}

// FUNCTION: STARFLEETOP 0x00688470
void tScrollBox::fn_00688470( short dx, short dy )
{
	for ( tVisObject *child = field_24; child; child = child->field_04 )
		child->fn_0067cd70( dx, dy );
}

// FUNCTION: STARFLEETOP 0x006884a0
void tScrollBox::fn_006884a0()
{
	int x = -field_138.m18;
	int y = -field_164.m18;
	field_10C.fn_00688270( x, y, true );
}

// Measures the children, moves them so that none starts right of or below the box's corner, and
// returns the distance moved.
// FUNCTION: STARFLEETOP 0x006884c0
tPoint tScrollBox::fn_006884c0()
{
	tRect bounds( 0, 0, 0, 0 );
	if ( field_24 )
	{
		for ( tVisObject *child = field_24; child; child = child->field_04 )
		{
			if ( child == field_24 )
				bounds = child->field_34;
			else
			{
				if ( child->field_34.left < bounds.left )
					bounds.left = child->field_34.left;
				if ( child->field_34.top < bounds.top )
					bounds.top = child->field_34.top;
				if ( child->field_34.right > bounds.right )
					bounds.right = child->field_34.right;
				if ( child->field_34.bottom > bounds.bottom )
					bounds.bottom = child->field_34.bottom;
			}
		}
		bounds.mOffset( -field_34.left, -field_34.top );
	}

	int x = bounds.left;
	int y = bounds.top;
	int width = bounds.mWidth();
	int height = bounds.mHeight();
	if ( x > 0 )
		x = 0;
	if ( y > 0 )
		y = 0;
	tPoint moved( x - bounds.left, y - bounds.top );
	if ( moved.x || moved.y )
		fn_00688470( moved.x, moved.y );
	fn_00688410( x, y, width, height );
	fn_00688630();
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
	return moved;
}

// Gives the two ranges the position, the largest position and the size of the box.
// FUNCTION: STARFLEETOP 0x00688630
void tScrollBox::fn_00688630()
{
	field_138.fn_006883d0( -field_10C.m18 );
	field_138.vfunction3( field_10C.m1c.x - field_34.mWidth() < 0 ? 0 : field_10C.m1c.x - field_34.mWidth() );
	field_138.fn_006716f0( field_34.mWidth() );
	field_164.fn_006883d0( -field_10C.m1a );
	field_164.vfunction3( field_10C.m1c.y - field_34.mHeight() < 0 ? 0 : field_10C.m1c.y - field_34.mHeight() );
	field_164.fn_006716f0( field_34.mHeight() );
}
