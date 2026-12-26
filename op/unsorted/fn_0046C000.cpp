// Unit:      unsorted/fn_0046C000.cpp
// Functions: 0x0046c055 to 0x0046c34f, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/fn_0046bc50_Object.h"
#include "unsorted/tSurface.h"

void __stdcall fn_0046beca( tSurface* surface, const tRect* clip, int color, const tRect* rect );


// HYPOTHESIS: a member of the class of 0x0046b6ac: it calls 0x0046bf4d on the same object, then
// draws a cross at the point held at 0x2c.
// FUNCTION: STARFLEETOP 0x0046c055
void fn_0046b6ac_Object::fn_0046c055( tSurface* surface, const tRect* clip, int param3 )
{
	fn_0046bf4d( surface, clip, param3 );
	surface->fn_006757f0( 0x7c00, m2c - 2, m30 - 2, m2c + 2, m30 + 2, 3, clip );
	surface->fn_006757f0( 0x7c00, m2c + 2, m30 - 2, m2c - 2, m30 + 2, 3, clip );
}

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of m0c and the rectangles at 0x34,
// 0x3c and 0x44; it draws the map when m0c is 1, or else the small rectangle, and keeps in m44
// the one drawn.
// HYPOTHESIS: partial: the original loads ecx with this before the call to 0x0046beca, so that is
// a member of this class; it is claimed as a free __stdcall function. The rest is the same.
// FUNCTION: STARFLEETOP 0x0046c0bd
void fn_0046b6ac_Object::fn_0046c0bd( tSurface* surface, const tRect* clip )
{
	if ( m0c == 1 ) {
		fn_0046bf4d( surface, clip, (int)&m34 );
		m44 = m34;
		((fn_0046bc50_Object*)this)->fn_0046bc72( 1, (int)surface, (int)clip );
		fn_0046beca( surface, clip, 0x7fff, &m34 );
		fn_0046bcbc( surface, clip );
		((fn_0046bc50_Object*)this)->fn_0046bc50( (int)surface, (int)clip );
	}
	else {
		fn_0046c055( surface, clip, (int)&m3c );
		m44 = m3c;
	}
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

// MATCH-ONLY: the SDK's inline tRect::mInset, which the shared tRect does not declare yet.
inline void fn_0046c18e_inset( tRect& rect, int deltaX, int deltaY )
{
	rect.left += (short)deltaX;  rect.right  -= (short)deltaX;
	rect.top  += (short)deltaY;  rect.bottom -= (short)deltaY;
}

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of the rectangles at 0x34 and 0x44
// and the point at 0x2c. It grows m44 by delta up to the size of the target, centres it on the
// point, keeps it inside m34 and says whether it has become the target.
// MATCH-ONLY: only the low byte of 0x0046c31b's result is used, though its claim returns int.
// FUNCTION: STARFLEETOP 0x0046c18e
unsigned char fn_0046b6ac_Object::fn_0046c18e( const tRect* target, int delta )
{
	fn_0046c18e_inset( m44, -delta, -delta );
	if ( delta < 0 ) {
		if ( m44.mWidth() < target->mWidth() )
			m44.right = m44.left + target->mWidth();
		if ( m44.mHeight() < target->mHeight() )
			m44.bottom = m44.top + target->mHeight();
	}
	else {
		if ( m44.mWidth() > target->mWidth() )
			m44.right = m44.left + target->mWidth();
		if ( m44.mHeight() > target->mHeight() )
			m44.bottom = m44.top + target->mHeight();
	}
	m44.mOffset( m2c - ( m44.left + m44.right ) / 2, m30 - ( m44.top + m44.bottom ) / 2 );
	if ( (unsigned char)((fn_0046c31b_owner*)&m44)->fn_0046c31b( *(const fn_0046c31b_owner*)target ) )
		return true;
	if ( m44.left < m34.left )
		m44.mOffset( m34.left - m44.left, 0 );
	else if ( m44.right > m34.right )
		m44.mOffset( m34.right - m44.right, 0 );
	if ( m44.top < m34.top )
		m44.mOffset( 0, m34.top - m44.top );
	else if ( m44.bottom > m34.bottom )
		m44.mOffset( 0, m34.bottom - m44.bottom );
	return (unsigned char)((fn_0046c31b_owner*)&m44)->fn_0046c31b( *(const fn_0046c31b_owner*)target );
}

// FUNCTION: STARFLEETOP 0x0046c31b
int fn_0046c31b_owner::fn_0046c31b( const fn_0046c31b_owner& other ) const
{
	return m00 == other.m00 && m02 == other.m02 && m04 == other.m04 && m06 == other.m06;
}

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of m0c, m54 and the rectangles. It
// draws one step of the change between the small rectangle (m3c) and the map (m34): m54 is 1 while
// it opens, 2 while it closes and 0 when it is still.
// FUNCTION: STARFLEETOP 0x0046c34f
void fn_0046b6ac_Object::fn_0046c34f( tSurface* surface, const tRect* clip )
{
	if ( m0c == 0 )
		return;
	switch ( m54 ) {
	case 2:
		if ( fn_0046c18e( &m3c, -10 ) ) {
			if ( fn_0046c167( -20 ) )
				m54 = 0;
			fn_0046c055( surface, clip, (int)&m44 );
		}
		else
			fn_0046bf4d( surface, clip, (int)&m44 );
		m10 = true;
		return;
	case 1:
		if ( fn_0046c167( 20 ) ) {
			if ( fn_0046c18e( &m34, 10 ) )
				m54 = 0;
			fn_0046bf4d( surface, clip, (int)&m44 );
		}
		else
			fn_0046c055( surface, clip, (int)&m44 );
		m10 = true;
		break;
	case 0:
		fn_0046c0bd( surface, clip );
		break;
	}
}
