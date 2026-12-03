// Unit:      unsorted/fn_0046B650.cpp
// Functions: 0x0046b650 to 0x0046bf4d, 22 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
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

// HYPOTHESIS: tMapFrame is likely a tVisObject (0x64 bytes, as allocated; its unit holds
// tObjBase's inline virtuals), but the call to slot 8 here sign-extends the four shorts to int,
// which tObjBase::vfunction9 as declared (short parameters) does not give. Only the slots used
// are declared, and the size is kept. Its constructor (0x0046c3ed) takes the creating object.
class tMapDisplay {
public:
	class tMapFrame {
	public:
		tMapFrame( fn_0046b6ac_Object* owner );
		virtual void vfunction1();
		virtual void vfunction2();
		virtual void vfunction3();
		virtual ~tMapFrame();
		virtual void vfunction5();
		virtual void vfunction6();
		virtual void vfunction7();
		virtual void vfunction8();
		virtual void vfunction9( int left, int top, int right, int bottom );
		char pad04[0x60];
	};
};

// HYPOTHESIS: the object at 0x00c690d0; slot 4 takes the frame, slot 5 the frame and a flag.
// Other units declare only non-virtual members for it.
class fn_0046b742_Owner {
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5( tMapDisplay::tMapFrame* frame );
	virtual void vfunction6( tMapDisplay::tMapFrame* frame, bool flag );
};

extern fn_0046b742_Owner* g_00c690d0;

// HYPOTHESIS: the symbol table gives no class for 0x0046b6ac, 0x0046b731 or 0x0046b742; they
// are taken to be one class from their adjacency. The vector member at 0x1c is destroyed after
// the destructor's call.
// HYPOTHESIS: 0x0046b800 is also a member, from its adjacency and its store of the flag at 0x10.
// HYPOTHESIS: 0x0046b650 is its constructor: it builds the vector that 0x0046b6ac destroys. The
// four-short members are taken to be tRect from the order its default constructor stores them.
// tState_Skirmish.h declares the same object as fn_0046b650_Object.
class fn_0046b6ac_Object {
public:
	fn_0046b6ac_Object();
	~fn_0046b6ac_Object();
	void fn_0046b6df( const tRect* rect, int param2, int param3 );
	void fn_0046b731();
	void fn_0046b742();
	void fn_0046b776();
	void fn_0046b800( int value );
	void fn_0046b830( int param1 );
	void fn_0046bacc();
	tPoint fn_0046bdbf( int column, int row );
	void fn_0046bb11();
	void fn_0046bb9c( fn_0046bb58_Object item, int param2, int param3, bool param4, int param5 );
	int m00;
	tMapDisplay::tMapFrame* m04;
	short m08;
	short m0a;
	int m0c;
	bool m10;
	char m11[0x01];
	tRect m12;
	fn_005717f7_vector m1c;
	char m2c[0x08];
	tRect m34;
	tRect m3c;
	tRect m44;
	int m4c;
	char m50[0x04];
	int m54;
};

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

// MATCH-ONLY: the library vector of pointers that the fn_005717f7_vector member stands for (its
// destructor is the folded 0x00571a7a); its size, index and clear are used.
// HYPOTHESIS: the elements are tObjects; the bytes show only a virtual destructor in slot 0.
inline std::vector< tObject* >& fn_0046bacc_objects( fn_005717f7_vector& v )
{
	return *(std::vector< tObject* >*)&v;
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

// HYPOTHESIS: the 0x1c-byte class whose copy constructor is 0x0046bb58; 0x0046bb9c takes it by
// value and destroys it. Only the int at 0x04 is read here.
class fn_0046bb58_Object {
public:
	fn_0046bb58_Object( const fn_0046bb58_Object& other );
	int m00;
	int m04;
	int m08;
	std::string m0c;
};

// HYPOTHESIS: declared only as far as 0x0046bb9c needs it: the size it allocates and the
// constructor it calls. The parameter types are taken from the values passed.
class tMapObject {
public:
	tMapObject( int param1, int param2, int param3, bool param4, int param5, int param6, std::string param7 );
	char pad00[0x0c];
	int m0c;
	char pad10[0x18];
	bool m28;
};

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

// HYPOTHESIS: the symbol table gives no class for 0x0046bc72 or 0x0046be61. The vector at 0x1c
// suggests the class above, but 0x0046bc50 is recorded under this name; the two arguments' types
// are not known. The vector's elements are taken to be tMapObjects, as 0x0046bb9c adds them.
class fn_0046bc50_Object {
public:
	void fn_0046bc50( int param1, int param2 );
	void fn_0046bc72( int index, int param1, int param2 );
	void fn_0046be61( int param1, int param2, tMapObject* object );
	char pad00[0x1c];
	fn_005717f7_vector m1c;
};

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

// HYPOTHESIS: a member of the class of 0x0046b6ac, from its use of the rectangle at 0x34; it maps
// a cell to the point at its middle, with the shorts at 0x08 and 0x0a as the numbers of cells.
// FUNCTION: STARFLEETOP 0x0046bdbf
tPoint fn_0046b6ac_Object::fn_0046bdbf( int column, int row )
{
	float width = (float)m34.mWidth() / m08;
	float height = (float)m34.mHeight() / m0a;
	float halfWidth = width / 2;
	float halfHeight = height / 2;
	tPoint point;
	point.x = (short)( column * width + halfWidth + m34.left );
	point.y = (short)( row * height + halfHeight + m34.top );
	return point;
}

// HYPOTHESIS: a free __stdcall function: it takes four stack arguments, loads ecx from the first
// for each call and the symbol table gives no class. It draws the four edges of the rectangle.
// FUNCTION: STARFLEETOP 0x0046beca
void __stdcall fn_0046beca( tSurface* surface, const tRect* clip, int color, const tRect* rect )
{
	surface->fn_006757f0( color, rect->left, rect->top, rect->right, rect->top, 1, clip );
	surface->fn_006757f0( color, rect->right, rect->top, rect->right, rect->bottom, 1, clip );
	surface->fn_006757f0( color, rect->left, rect->bottom, rect->right, rect->bottom, 1, clip );
	surface->fn_006757f0( color, rect->left, rect->top, rect->left, rect->bottom, 1, clip );
}
