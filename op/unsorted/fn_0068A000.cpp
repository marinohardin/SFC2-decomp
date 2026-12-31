// Unit:      unsorted/fn_0068A000.cpp
// Functions: 0x0068a240 to 0x0068a7f0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/tSlider.h"
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/fn_006868b0.h"
#define fn_0068A000_cpp	// MATCH-ONLY: tSurface.h declares 0x00692b40 for this unit
#include "unsorted/tSurface.h"
#include "unsorted/fn_006795f0_write.h"

// HYPOTHESIS: the 0x30 bytes 0x0068a340 copy-constructs in place; neither the class nor its
// members' meaning is known.
class fn_0068a340_Value
{
public:
	int field_0;
	tString field_4;
	int field_2C;
};

// HYPOTHESIS: three words the copy of the text object moves as one member.
struct fn_0068a470_Words
{
	int field_0;
	int field_4;
	int field_8;
};

// FUNCTION: STARFLEETOP 0x0068a240
void tSlider::vfunction53()
{
	vfunction50();
}

// FUNCTION: STARFLEETOP 0x0068a250
void tSlider::vfunction37( tAsset *asset )
{
	fn_00687c30( asset, 0 );
}

// FUNCTION: STARFLEETOP 0x0068a260
int tSlider::vfunction20()
{
	return field_114;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068a270
tSlider *tSlider::scalar_deleting_destructor( unsigned char flags )
{
	this->tSlider::~tSlider();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: 0x0068a290 expands this, which another unit defines out of line.
inline tControl::~tControl() { fn_00686060(); }

// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x0068a290
tSlider::~tSlider()
{
}

// FUNCTION: STARFLEETOP 0x0068a330 ??_EtSlider@@WOE@AEPAXI@Z

// HYPOTHESIS: a copy built in place, as the library's construct helper does.
// FUNCTION: STARFLEETOP 0x0068a340
void fn_0068a340( fn_0068a340_Value *p, const fn_0068a340_Value &v )
{
	new ( p ) fn_0068a340_Value( v );
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x0068a3c0
void fn_0068a3c0()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0068a3d0
void fn_0068a440_Object::fn_0068a3d0( int a )
{
	if ( !(unsigned char)( (unsigned int)field_28[ 0 ] >> 8 ) )
		field_28[ 0 ] |= a & 0xff00;
	if ( !(unsigned char)field_28[ 0 ] )
		field_28[ 0 ] |= a & 0xff;
	if ( !(unsigned char)( (unsigned int)field_28[ 0 ] >> 16 ) )
		field_28[ 0 ] |= a & 0xff0000;
	if ( !(unsigned char)( (unsigned int)field_28[ 0 ] >> 24 ) )
		field_28[ 0 ] |= a & 0xff000000;
}

// FUNCTION: STARFLEETOP 0x0068a440
fn_0068a440_Object::fn_0068a440_Object()
{
	field_28[ 1 ] = 0x80000000;
	field_28[ 0 ] = 0;
	field_28[ 2 ] = 0;
	field_28[ 3 ] = 0;
	field_38 = 0;
}

// FUNCTION: STARFLEETOP 0x0068a470
fn_0068a440_Object::fn_0068a440_Object( const fn_0068a440_Object &other )
{
	field_28[ 0 ] = other.field_28[ 0 ];
	*(fn_0068a470_Words *)&field_28[ 1 ] = *(const fn_0068a470_Words *)&other.field_28[ 1 ];
	field_38 = other.field_38;
	field_0 = other.field_0;
}

// HYPOTHESIS: the writer of the last three words (colours, perhaps) returns the stream it was
// given, where the long's writer returns what slot 3 does.
static inline tStream& fn_0068a4e0_write( tStream& s, int v )
{
	fn_006795f0_write( s, v );
	return s;
}

// Writes the text, the four words and the short.
// FUNCTION: STARFLEETOP 0x0068a4e0
tStream& fn_0068a440_Object::fn_0068a4e0( tStream& s )
{
	fn_006795f0_write( s << field_0, field_28[ 0 ] );
	fn_0068a4e0_write( fn_0068a4e0_write( fn_0068a4e0_write( s, field_28[ 1 ] ), field_28[ 2 ] ),
		field_28[ 3 ] );
	return s << (unsigned short)field_38;
}

// Reads what 0x0068a4e0 writes.
// FUNCTION: STARFLEETOP 0x0068a600
void fn_0068a440_Object::fn_0068a600( tStream& s )
{
	unsigned short* p = (unsigned short*)&field_28[ 0 ];
	tStream& t = s >> field_0;
	t.fn_slot2( p, 4 );
	if ( t.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	p = (unsigned short*)&field_28[ 1 ];
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	p = (unsigned short*)&field_28[ 2 ];
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	p = (unsigned short*)&field_28[ 3 ];
	s.fn_slot2( p, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = p[1];
		unsigned short lo = p[0];
		p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	unsigned short* q = (unsigned short*)&field_38;
	s.fn_slot2( q, 2 );
	if ( s.fSwap )
		*q = (unsigned short)( ( *q >> 8 ) | ( *q << 8 ) );
}

// Draws the text in the colour of the state, or in the first colour when the state has none.
// FUNCTION: STARFLEETOP 0x0068a700
void fn_0068a440_Object::fn_0068a700( tSurface *surface, const tString &text, fn_006868b0 place, int a,
	const tRect *area )
{
	if ( text.mStrLen() && surface )
	{
		tRect visible( *(const tRect *)&place );
		visible.mClip( area );
		if ( !visible.mIsEmpty() )
		{
			unsigned int color = field_28[ 1 + a ];
			if ( color == 0 )
				color = field_28[ 1 ];
			if ( !( color & 0x80000000 ) )
				color &= 0xff;
			surface->fn_00692b40( (const tRect *)&place, 0, 0, (unsigned short)color, field_28[ 0 ],
				( (tString &)text ).mWideStr(), area );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0068a7f0
void fn_0068a440_Object::fn_0068a7f0( tVisObject *object, const tString &text, fn_006868b0 place,
	const tRect *area )
{
	if ( object )
	{
		tSurface *surface = object->field_14;
		if ( surface )
		{
			int state = 0;
			if ( object->vfunction14() )
				state = 2;
			// HYPOTHESIS: the rectangle constructor reads the place's four words.
			fn_0068a700( surface, text, fn_006868b0( (const tRect *)&place ), state, area );
		}
	}
}
