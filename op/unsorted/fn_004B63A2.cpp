#include "unsorted/tGLPixFmt.h"

// HYPOTHESIS: the game's out-of-line copy of the SDK library's colour packing (0x006b0b00).
// FUNCTION: STARFLEETOP 0x004b65af
unsigned long tGLPixFmt::operator()( const tGLRgbQuad& color ) const
{
	return ( ( color.field_0x02 >> field_0004.field_0004 ) << field_0004.field_0008 ) |
		( ( color.field_0x01 >> field_0010.field_0004 ) << field_0010.field_0008 ) |
		( ( color.field_0x00 >> field_001c.field_0004 ) << field_001c.field_0008 ) |
		( ( color.field_0x03 >> field_0028.field_0004 ) << field_0028.field_0008 );
}
