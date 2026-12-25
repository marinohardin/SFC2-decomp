// Unit:      unsorted/fn_004B0000.cpp
// Functions: 0x004b0016 to 0x004b05f8, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "unsorted/tState_Tactical.h"
#include "unsorted/tApp3dBase.h"

// The bounds the grid's lines are tested against: the least x and y, then the greatest.
extern float g_00919940;
extern float g_00919944;
extern float g_00919948;
extern float g_0091994c;
extern float g_00919950;
extern float g_00919954;

// HYPOTHESIS: a function pointer at 0x008ac574 that stores the square root of its first argument
// through its second.
extern void (*g_p008ac574)(float, float *);

// The C runtime's pow by its use here, still unnamed in the symbol table.
extern "C" double fn_00739769(double, double);

// HYPOTHESIS: two coordinates passed and stored together; the type is not named.
struct fn_004b00bb_point
{
	float x;
	float y;
};

// HYPOTHESIS: a window of four cells by four around a point, with the cell sizes in the two
// globals; the class and its members are not named.
class fn_004b00bb_owner
{
public:
	void fn_004b00bb( fn_004b00bb_point point );
	// HYPOTHESIS: a member, as 0x004b01ce loads this before calling it; it does not use this.
	void fn_004b0136( tView3D *view, tPoint3 from, tPoint3 to );
	void fn_004b01ce( tView3D *view );

	fn_004b00bb_point m_00;
	fn_004b00bb_point m_08;
	fn_004b00bb_point m_10;
};

#define MAX( a, b ) ( ( a ) > ( b ) ? ( a ) : ( b ) )
#define MIN( a, b ) ( ( a ) < ( b ) ? ( a ) : ( b ) )

// FUNCTION: STARFLEETOP 0x004b0016
void fn_004b05f8_owner::fn_004b0016( float *rgb )
{
	field_0c.x = MIN( MAX( rgb[0], 0.0f ), 1.0f );
	field_0c.y = MIN( MAX( rgb[1], 0.0f ), 1.0f );
	field_0c.z = MIN( MAX( rgb[2], 0.0f ), 1.0f );
}

// FUNCTION: STARFLEETOP 0x004b00bb
void fn_004b00bb_owner::fn_004b00bb( fn_004b00bb_point point )
{
	m_00 = point;
	m_08.x = ( floor( m_00.x / g_00919954 ) - 2.0 ) * g_00919954;
	m_08.y = ( floor( m_00.y / g_00919950 ) - 2.0 ) * g_00919950;
	m_10.x = g_00919954 * 4.0f + m_08.x;
	m_10.y = g_00919950 * 4.0f + m_08.y;
}

// Submits one line of the grid, unless both ends are beyond the same bound.
// FUNCTION: STARFLEETOP 0x004b0136
void fn_004b00bb_owner::fn_004b0136( tView3D *view, tPoint3 from, tPoint3 to )
{
	if ( from.x < g_00919940 && to.x < g_00919940 )
		return;
	if ( from.x > g_00919948 && to.x > g_00919948 )
		return;
	if ( from.y < g_00919944 && to.y < g_00919944 )
		return;
	if ( from.y > g_0091994c && to.y > g_0091994c )
		return;
	view->mVtxCoord( from );
	view->mVtxCoord( to );
}

// Draws the window as a grid of four cells by four, each side in four pieces, sunk most at the
// point the window is around.
// FUNCTION: STARFLEETOP 0x004b01ce
void fn_004b00bb_owner::fn_004b01ce( tView3D *view )
{
	static tPoint3 points[17][17];
	float stepX = g_00919954 * 0.25f;
	float stepY = g_00919950 * 0.25f;
	float width = m_10.x - m_08.x;
	float height = m_10.y - m_08.y;
	float size;
	g_p008ac574( height * height + width * width, &size );
	int row, col;
	float y = m_08.y;
	for ( row = 0; row < 17; row++ )
	{
		float x = m_08.x;
		for ( col = 0; col < 17; col++ )
		{
			float dx = x - m_00.x;
			float dy = y - m_00.y;
			points[row][col].x = x;
			points[row][col].y = y;
			points[row][col].z = -20.0 / fn_00739769( 2.71828182845904, ( dy * dy + dx * dx ) / size );
			x += stepX;
		}
		y += stepY;
	}
	view->mBeginPrimitive( (ePrimitiveType)1 );
	for ( row = 0; row < 4; row++ )
	{
		for ( col = 0; col < 4; col++ )
		{
			for ( int i = 0; i < 4; i++ )
			{
				fn_004b0136( view, points[row * 4][col * 4 + i], points[row * 4][col * 4 + i + 1] );
				fn_004b0136( view, points[row * 4 + i][col * 4], points[row * 4 + i + 1][col * 4] );
			}
		}
	}
	view->mEndPrimitive();
}

// Submits a horizontal line, less the parts inside the rectangles.
// FUNCTION: STARFLEETOP 0x004b0388
void fn_004b05f8_owner::fn_004b0388( tView3D *view, float x0, float x1, float y )
{
	if ( x0 > x1 )
	{
		float swap = x0;
		x0 = x1;
		x1 = swap;
	}
	for ( int i = 0; i < field_19c; i++ )
	{
		tPoint2 low = field_1c[i].field_08;
		tPoint2 high = field_1c[i].field_10;
		if ( y > low.y && y < high.y )
		{
			if ( x0 >= low.x && x1 <= high.x )
				return;
			if ( x0 < low.x && x1 > low.x )
			{
				fn_004b0388( view, x0, low.x, y );
				fn_004b0388( view, low.x, x1, y );
				return;
			}
			if ( x0 < high.x && x1 > high.x )
			{
				fn_004b0388( view, high.x, x1, y );
				fn_004b0388( view, x0, high.x, y );
				return;
			}
		}
	}
	view->mVtxCoord( x0, y, 0.0f );
	view->mVtxCoord( x1, y, 0.0f );
}

// The same for a vertical line.
// FUNCTION: STARFLEETOP 0x004b04c0
void fn_004b05f8_owner::fn_004b04c0( tView3D *view, float y0, float y1, float x )
{
	if ( y0 > y1 )
	{
		float swap = y0;
		y0 = y1;
		y1 = swap;
	}
	for ( int i = 0; i < field_19c; i++ )
	{
		tPoint2 low = field_1c[i].field_08;
		tPoint2 high = field_1c[i].field_10;
		if ( x > low.x && x < high.x )
		{
			if ( y0 >= low.y && y1 <= high.y )
				return;
			if ( y0 < low.y && y1 > low.y )
			{
				fn_004b04c0( view, y0, low.y, x );
				fn_004b04c0( view, low.y, y1, x );
				return;
			}
			if ( y0 < high.y && y1 > high.y )
			{
				fn_004b04c0( view, high.y, y1, x );
				fn_004b04c0( view, y0, high.y, x );
				return;
			}
		}
	}
	view->mVtxCoord( x, y0, 0.0f );
	view->mVtxCoord( x, y1, 0.0f );
}
