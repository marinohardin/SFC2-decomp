// Unit:      unsorted/fn_005B6A41.cpp
// Functions: 0x005b6a41 to 0x005b6b81, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCompressedPosition.h"
#include "Common/DataStore/DataStoreInput.h"

// HYPOTHESIS: the two coordinates are read as longs.
// FUNCTION: STARFLEETOP 0x005b6a41
void tCompressedPosition::fn_005b6a41( nDataStore::tInput& input )
{
	input >> reinterpret_cast<long&>( m_0c ) >> reinterpret_cast<long&>( m_10 );
}

// The original tests m_0c against both limits.
// FUNCTION: STARFLEETOP 0x005b6a5c
bool tHexPoint::fn_005b6a5c( int a, int b )
{
	if( m_0c < 0 || m_10 < 0 || ( a > 0 && b > 0 && ( m_0c >= a || m_0c >= b ) ) )
	{
		return false;
	}
	return true;
}

// HYPOTHESIS: whether the point is one of this hex's neighbours within the range, on a map of the
// given width and height. The two corners the staggered columns push out of reach are left out.
// FUNCTION: STARFLEETOP 0x005b6a8b
bool tHexPoint::fn_005b6a8b( const tHexPoint& point, int width, int height, int range )
{
	int x = point.fn_0055f269();
	int y = point.fn_005e8f21();
	bool result = x >= m_0c - range && x <= m_0c + range && y >= m_10 - range && y <= m_10 + range;

	if( x == m_0c && y == m_10 )
	{
		result = false;
	}

	if( m_0c % 2 == 0 )
	{
		if( ( y == m_10 + range && x == m_0c + range ) || ( y == m_10 + range && x == m_0c - range ) )
		{
			result = false;
		}
	}
	else
	{
		if( ( y == m_10 - range && x == m_0c + range ) || ( y == m_10 - range && x == m_0c - range ) )
		{
			result = false;
		}
	}

	if( x < 0 || y < 0 || x >= width || y >= height )
	{
		result = false;
	}

	return result;
}

// FUNCTION: STARFLEETOP 0x005b6b62
bool tHexPoint::fn_005b6b62( int x, int y )
{
	m_0c = x;
	m_10 = y;
	return true;
}

// FUNCTION: STARFLEETOP 0x005b6b75
bool tHexPoint::fn_005b6b75( int x )
{
	m_0c = x;
	return true;
}

// FUNCTION: STARFLEETOP 0x005b6b81
bool tHexPoint::fn_005b6b81( int y )
{
	m_10 = y;
	return true;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b6ba2
void fn_005b6ba2()
{
	atexit( fn_004bd431 );
}
