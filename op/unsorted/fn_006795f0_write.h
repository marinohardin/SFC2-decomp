//	fn_006795f0_write.h: the long writer that 0x006795f0 and 0x00679760 expand.

#ifndef fn_006795f0_write_h
#define fn_006795f0_write_h 1

#include "Tiger/tStream.h"
#include "unsorted/fn_0068a440_Object.h"

// MATCH-ONLY: tStream::operator<<( unsigned long ) as tStream.h has it swaps a copy of the value;
// these two functions swap the argument in place. The exe has no copy of its own.
inline tStream& fn_006795f0_write( tStream& s, unsigned long v )
{
	if ( s.fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		( (unsigned short*)&v )[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		( (unsigned short*)&v )[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s.fn_slot3( &v, 4 );
}

// MATCH-ONLY: the object's writer in the same form, so that the writes make one expression, which
// keeps the two values in stack slots of their own.
inline tStream& fn_006795f0_write( tStream& s, fn_0068a440_Object& x )
{
	x.fn_0068a4e0( s );
	return s;
}

// MATCH-ONLY: two shorts (a width and a height) written as one value, for the same reason:
// 0x0067a470 and 0x0067a760 go on with the stream itself after the pair.
inline tStream& fn_006795f0_write( tStream& s, const short& w, const short& h )
{
	s << (unsigned short)w << (unsigned short)h;
	return s;
}

#endif	// fn_006795f0_write_h
