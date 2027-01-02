// Unit:      unsorted/fn_0046B650.cpp
// Functions: 0x0046b650 to 0x0046bf4d, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <string>
#include <typeinfo>
#include <vector>
#include "Common/Object.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tSurface.h"

class fn_0046b6ac_Object;
class fn_0046bb58_Object;
class fn_00534461_entry;
template<> void std::vector< fn_00534461_entry* >::insert( iterator _P, size_type _M, fn_00534461_entry* const& _X );
#include "unsorted/tMapDisplay__tMapFrame.h"
// The class is in unsorted/tMapDisplay__tMapFrame.h; empty lines keep the line numbers.
template<> inline std::vector< tObject* >::iterator std::vector< tObject* >::erase( iterator _F, iterator _L );



















// The class is in unsorted/fn_0046b742_Owner.h; empty lines keep the line numbers.
#include "unsorted/fn_0046b742_Owner.h"












// The class is in unsorted/fn_0046b6ac_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_0046b6ac_Object.h"





































// HYPOTHESIS: a global tMatrix at 0x0090e190; its name is not known.
// FUNCTION: STARFLEETOP 0x0046b62d
// FUNCTION: STARFLEETOP 0x0046b63e
tMatrix g_0090e190;

// FUNCTION: STARFLEETOP 0x0046b650
fn_0046b6ac_Object::fn_0046b6ac_Object()
{
	m04 = 0;
	m00 = 0;
}

// FUNCTION: STARFLEETOP 0x0046b6ac
fn_0046b6ac_Object::~fn_0046b6ac_Object()
{
	fn_0046b731();
}

// FUNCTION: STARFLEETOP 0x0046b6df
void fn_0046b6ac_Object::fn_0046b6df( const tRect* rect, int param2, int param3 )
{
	m00 = param3;
	fn_0046b731();
	m0c = 0;
	m10 = false;
	m12 = *rect;
	m4c = 0;
	fn_0046b830( param2 );
	fn_0046bb11();
}

// FUNCTION: STARFLEETOP 0x0046b731
void fn_0046b6ac_Object::fn_0046b731()
{
	fn_0046bacc();
	fn_0046b742();
}

// FUNCTION: STARFLEETOP 0x0046b742
void fn_0046b6ac_Object::fn_0046b742()
{
	m10 = false;
	if ( m04 ) {
		if ( g_00c690d0 )
			g_00c690d0->vfunction6( m04, true );
		delete m04;
		m04 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0046b776
void fn_0046b6ac_Object::fn_0046b776()
{
	m04 = new tMapDisplay::tMapFrame( this );
	if ( g_00c690d0 ) {
		g_00c690d0->vfunction5( m04 );
		m04->vfunction9( m12.left, m12.top, m12.right, m12.bottom );
	}
	else {
		delete m04;
		m04 = 0;
	}
	if ( m0c == 2 )
		m4c = 0;
}

// FUNCTION: STARFLEETOP 0x0046b800
void fn_0046b6ac_Object::fn_0046b800( int value )
{
	if ( value == m0c || m0c == 0 )
		m54 = 0;
	else if ( value == 1 )
		m54 = 1;
	else
		m54 = 2;
	m0c = value;
	m10 = true;
}

// HYPOTHESIS: the parameter is the address of a point, declared int as 0x0046b6df passes it on.
// FUNCTION: STARFLEETOP 0x0046b830
void fn_0046b6ac_Object::fn_0046b830( int param1 )
{
	const tPoint* point = (const tPoint*)param1;
	m2c = point->x;
	m30 = point->y;
	fn_0046b96f();

	m3c.left = m2c - m08 / 4;
	m3c.right = m2c + m08 / 4;
	m3c.top = m30 - m0a / 4;
	m3c.bottom = m30 + m0a / 4;

	int size = ( m12.mWidth() < m12.mHeight() ? m12.mWidth() : m12.mHeight() ) - 10;
	m34.left = ( m12.mWidth() - size ) / 2 + m12.left;
	m34.top = ( m12.mHeight() - size ) / 2 + m12.top;
	m34.right = m34.left + size;
	m34.bottom = m34.top + size;

	m50 = m3c.left - m12.left;
	m50 = m50 > m3c.top - m12.top ? m50 : m3c.top - m12.top;
	m50 = m50 > m12.right - m3c.right ? m50 : m12.right - m3c.right;
	m50 = m50 > m12.bottom - m3c.bottom ? m50 : m12.bottom - m3c.bottom;
	fn_0046b776();
}

#include "Source/Scripting/ScriptMapData.h"

// HYPOTHESIS: a member of the class above, from its use of m00, m08 and m0a; m00 is then the
// script's map data.
// FUNCTION: STARFLEETOP 0x0046b96f
void fn_0046b6ac_Object::fn_0046b96f()
{
	tMapObjectPoint size = ((const tScriptMapData*)m00)->mGetMapDimension();
	m08 = (short)size.fX;
	m0a = (short)size.fY;
}

// MATCH-ONLY: the library vector of pointers that the fn_005717f7_vector member stands for (its
// destructor is the folded 0x00571a7a); its size, index and clear are used.
// HYPOTHESIS: the elements are tObjects; the bytes show only a virtual destructor in slot 0.
inline std::vector< tObject* >& fn_0046bacc_objects( fn_005717f7_vector& v )
{
	return *(std::vector< tObject* >*)&v;
}

#include "Tiger/tstring.h"
#include "unsorted/tHelpMgr_Base.h"
#include "unsorted/tMapObject.h"

int fn_0046aa04();
int fn_0046aa0a();

extern tHelpMgr_Base *g_009252b4;
// HYPOTHESIS: names by the object's type: m04 in 0x0046b995, m0c in 0x0046be61.
extern const char* g_00846c00[];

// MATCH-ONLY: tRect::mPointInside, which the original inlines here; tVisObject.h declares it out of
// line for the unit that claims its copy at 0x004c855e.
inline unsigned char fn_0046b995_inside( const tRect& rect, int x, int y )
{
	return ( ( rect.left <= (short)x ) && ( rect.top <= (short)y )
		&& ( rect.right > (short)x ) && ( rect.bottom > (short)y ) );
}

// HYPOTHESIS: a member of the class above, from its use of m04, m10 and the vector at 0x1c. It
// hands the help manager the name of the object under the mouse, or an empty string.
// FUNCTION: STARFLEETOP 0x0046b995
void fn_0046b6ac_Object::fn_0046b995()
{
	if ( !m04 )
		return;
	if ( m10 ) {
		m10 = false;
		((tVisObject*)m04)->fn_0045f4c2();
	}
	tString name;
	if ( m0c == 1 ) {
		int x = fn_0046aa04();
		int y = fn_0046aa0a();
		if ( fn_0046b995_inside( m34, x, y ) ) {
			std::vector< tMapObject* >& objects = *(std::vector< tMapObject* >*)&m1c;
			int i = objects.size();
			while ( i-- != 0 ) {
				if ( !objects[i]->m28 )
					continue;
				tPoint point = fn_0046bdbf( objects[i]->m20.m_field0, objects[i]->m20.m_field4 );
				tRect rect( -5, -5, 5, 5 );
				rect.mOffset( point.x, point.y );
				if ( fn_0046b995_inside( rect, x, y ) ) {
					name = g_00846c00[objects[i]->m04.fObjectType];
					break;
				}
			}
		}
	}
	g_009252b4->fn_004c51fb( name.mCharStr() );
}

// HYPOTHESIS: a member of the class above, from its adjacency and its use of the vector at 0x1c.

// FUNCTION: STARFLEETOP 0x0046bacc
void fn_0046b6ac_Object::fn_0046bacc()
{
	int i = fn_0046bacc_objects( m1c ).size();
	while ( i-- != 0 )
		delete fn_0046bacc_objects( m1c )[i];
	fn_0046bacc_objects( m1c ).clear();
}

#include "unsorted/fn_0046bb58_Object.h"
// The class is in that header; empty lines keep the line numbers.









#include "unsorted/tMapObject.h"
// The class is in unsorted/tMapObject.h; empty lines keep the line numbers.









// HYPOTHESIS: the 0x2c-byte element of the vector walked by 0x0046bb11.
struct fn_0046bb11_Entry {
	int m00;
	fn_0046bb58_Object m04;
	int m20;
	int m24;
	bool m28;
};

// MATCH-ONLY: the call goes to 0x00533b6b, which returns the address of the member at 0x08 and
// is named type_info::raw_name in the symbol table (identical bodies fold to one address).
// HYPOTHESIS: the object at m00 holds the vector of entries there.
inline std::vector< fn_0046bb11_Entry >& fn_0046bb11_entries( int object )
{
	return *(std::vector< fn_0046bb11_Entry >*)((const type_info*)object)->raw_name();
}

// FUNCTION: STARFLEETOP 0x0046bb11
void fn_0046b6ac_Object::fn_0046bb11()
{
	std::vector< fn_0046bb11_Entry >& entries = fn_0046bb11_entries( m00 );
	for ( std::vector< fn_0046bb11_Entry >::iterator it = entries.begin(); it != entries.end(); ++it )
		fn_0046bb9c( it->m04, it->m20, it->m24, it->m28, it->m04.m04 );
}

// HYPOTHESIS: the string at 0x0c is taken from the calls to 0x005da20a and 0x00403b49.
// FUNCTION: STARFLEETOP 0x0046bb58
fn_0046bb58_Object::fn_0046bb58_Object( const fn_0046bb58_Object& other )
	: m00( other.m00 ), m04( other.m04 ), m08( other.m08 ), m0c( other.m0c )
{
}

// MATCH-ONLY: the push_back called is 0x00534e70, the folded push_back of the pointer vectors,
// which the symbol table names for fn_00534461_entry pointers.
inline std::vector< fn_00534461_entry* >& fn_0046bb9c_objects( fn_005717f7_vector& v )
{
	return *(std::vector< fn_00534461_entry* >*)&v;
}

// FUNCTION: STARFLEETOP 0x0046bb9c
void fn_0046b6ac_Object::fn_0046bb9c( fn_0046bb58_Object item, int param2, int param3, bool param4, int param5 )
{
	if ( item.m00 ) {
		tMapObject* object = new tMapObject( item.m00, param2, param3, param4 != 0, param5, item.m08, item.m0c );
		fn_0046bb9c_objects( m1c ).push_back( (fn_00534461_entry* const&)object );
	}
}

// The class is in unsorted/fn_0046bc50_Object.h; empty lines keep the line numbers.
#include "unsorted/fn_0046bc50_Object.h"










// FUNCTION: STARFLEETOP 0x0046bc50
void fn_0046bc50_Object::fn_0046bc50( int param1, int param2 )
{
	for ( int i = 2; i < 0x16; i++ )
		fn_0046bc72( i, param1, param2 );
}

// FUNCTION: STARFLEETOP 0x0046bc72
void fn_0046bc50_Object::fn_0046bc72( int index, int param1, int param2 )
{
	int i = fn_0046bacc_objects( m1c ).size();
	while ( i-- != 0 ) {
		tMapObject* object = (tMapObject*)fn_0046bacc_objects( m1c )[i];
		if ( object->m0c == index && object->m28 )
			fn_0046be61( param1, param2, object );
	}
}

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of m08, m0a and the rectangle at
// 0x34; it draws the lines of the map's grid, every second one when the cells are small.
// FUNCTION: STARFLEETOP 0x0046bcbc
void fn_0046b6ac_Object::fn_0046bcbc( tSurface* surface, const tRect* clip )
{
	if ( m0a == 0 || m08 == 0 )
		return;

	int step = m34.mWidth() / m08 < 10 ? 2 : 1;
	tPoint first = fn_0046bdbf( 0, 0 );
	for ( int row = 0; row < m0a; row += step ) {
		tPoint last = fn_0046bdbf( m08 - 1, row );
		surface->fn_006757f0( 0x18c6, first.x, last.y, last.x, last.y, 1, clip );
	}

	step = m34.mHeight() / m0a < 10 ? 2 : 1;
	for ( int column = 0; column < m08; column += step ) {
		tPoint last = fn_0046bdbf( column, m0a - 1 );
		surface->fn_006757f0( 0x18c6, last.x, first.y, last.x, last.y, 1, clip );
	}
}

#include "unsorted/tListBox_Base.h"
#include "unsorted/fn_004D3143.h"

void fn_004d334f( long arg1 );

// HYPOTHESIS: the first two parameters are the surface and the clip rectangle, declared int as
// 0x0046bc50 passes them on.
// MATCH-ONLY: the result of 0x004d334f is used, though its claim returns nothing.
// FUNCTION: STARFLEETOP 0x0046be61
void fn_0046bc50_Object::fn_0046be61( int param1, int param2, tMapObject* object )
{
	tPoint point = ((fn_0046b6ac_Object*)this)->fn_0046bdbf( object->m20.m_field0, object->m20.m_field4 );
	c_00677060_Result* asset = g_00c69100.fn_00677060( ((long (*)( long ))&fn_004d334f)( (long)g_00846c00[object->m04.fTacticalMapIcon] ) );
	if ( asset ) {
		c_tScrollBar_FieldA8* image = g_00c69100.fn_00677380( asset->field_128[0] );
		if ( image )
			((tSurface*)param1)->fn_00675280( image, point.x, point.y, (const tRect*)param2, 0, 1 );
	}
}

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of the rectangle at 0x34; it maps
// a cell to the point at its middle, with the shorts at 0x08 and 0x0a as the numbers of cells.
// MATCH-ONLY: the parentheses around the two divisions: without them the compiler moves the loads
// of bottom and top before the division for the width.
// FUNCTION: STARFLEETOP 0x0046bdbf
tPoint fn_0046b6ac_Object::fn_0046bdbf( int column, int row )
{
	float width = ( (float)m34.mWidth() / m08 );
	float height = ( (float)m34.mHeight() / m0a );
	float halfWidth = width / 2;
	float halfHeight = height / 2;
	tPoint point;
	point.x = (short)( column * width + halfWidth + m34.left );
	point.y = (short)( row * height + halfHeight + m34.top );
	return point;
}

// A member that does not use this: 0x0046bf4d and 0x0046c0bd load their own this into ecx for the
// call. It draws the four edges of the rectangle.
// FUNCTION: STARFLEETOP 0x0046beca
void fn_0046b6ac_Object::fn_0046beca( tSurface* surface, const tRect* clip, int color, const tRect* rect )
{
	surface->fn_006757f0( color, rect->left, rect->top, rect->right, rect->top, 1, clip );
	surface->fn_006757f0( color, rect->right, rect->top, rect->right, rect->bottom, 1, clip );
	surface->fn_006757f0( color, rect->left, rect->bottom, rect->right, rect->bottom, 1, clip );
	surface->fn_006757f0( color, rect->left, rect->top, rect->left, rect->bottom, 1, clip );
}



// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of m12 and m4c. It fills the
// rectangle, draws its frame and joins it to the edges of m12 with four lines that grow with m4c.
// The third parameter is the address of the rectangle, declared int as 0x0046c055 passes it on.
// FUNCTION: STARFLEETOP 0x0046bf4d
void fn_0046b6ac_Object::fn_0046bf4d( tSurface* surface, const tRect* clip, int param3 )
{
	const tRect* rect = (const tRect*)param3;
	surface->fn_006755b0( 0, rect, clip, 0, 1, 0 );
	fn_0046beca( surface, clip, 0x7fff, rect );
	if ( m4c ) {
		int x = ( rect->left + rect->right ) / 2;
		int y = ( rect->top + rect->bottom ) / 2;
		surface->fn_006757f0( 0x7fff, m12.left, y, m12.left + m4c < rect->left ? m12.left + m4c : rect->left, y, 1, clip );
		surface->fn_006757f0( 0x7fff, x, m12.top, x, m12.top + m4c < rect->top ? m12.top + m4c : rect->top, 1, clip );
		surface->fn_006757f0( 0x7fff, m12.right - m4c > rect->right ? m12.right - m4c : rect->right, y, m12.right, y, 1, clip );
		surface->fn_006757f0( 0x7fff, x, m12.bottom - m4c > rect->bottom ? m12.bottom - m4c : rect->bottom, x, m12.bottom, 1, clip );
	}
}
