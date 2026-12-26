// Unit:      unsorted/fn_0068A000.cpp
// Functions: 0x0068a240 to 0x0068a7f0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/tSlider.h"
#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/fn_006868b0.h"
#include "unsorted/tVisObject.h"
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

// HYPOTHESIS: a copy built in place, as the library's construct helper does.
// FUNCTION: STARFLEETOP 0x0068a340
void fn_0068a340( fn_0068a340_Value *p, const fn_0068a340_Value &v )
{
	new ( p ) fn_0068a340_Value( v );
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
