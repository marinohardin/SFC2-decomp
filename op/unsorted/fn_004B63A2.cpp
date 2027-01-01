#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/fn_00919f00_object.h"

// HYPOTHESIS: a global tMatrix at 0x00919f80; its name is not known.
// FUNCTION: STARFLEETOP 0x004b6375
// FUNCTION: STARFLEETOP 0x004b6386
tMatrix g_00919f80;

// HYPOTHESIS: the definition of the static object at 0x00919f00; the compiler emits its initializer
// and its atexit registration.
// FUNCTION: STARFLEETOP 0x004b63b8
// FUNCTION: STARFLEETOP 0x004b63ac
// FUNCTION: STARFLEETOP 0x004b63a2
fn_00919f00_object g_00919f00;

// The constructor of the static object at 0x00919f00.
// FUNCTION: STARFLEETOP 0x004b63c2
fn_00919f00_object::fn_00919f00_object()
	: field_60( (eTypeface)0xcb, (eFontStyle)1, (ePointSize)8 )
{
}

// HYPOTHESIS: the game's out-of-line copy of the SDK library's colour packing (0x006b0b00).
// FUNCTION: STARFLEETOP 0x004b65af
unsigned long tGLPixFmt::operator()( const tGLRgbQuad& color ) const
{
	return ( ( color.field_0x02 >> field_0004[0].field_0004 ) << field_0004[0].field_0008 ) |
		( ( color.field_0x01 >> field_0004[1].field_0004 ) << field_0004[1].field_0008 ) |
		( ( color.field_0x00 >> field_0004[2].field_0004 ) << field_0004[2].field_0008 ) |
		( ( color.field_0x03 >> field_0004[3].field_0004 ) << field_0004[3].field_0008 );
}
