// Unit:      unsorted/fn_00685000.cpp
// Functions: 0x00685090 to 0x00685ac0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tSpriteCntl_stream 1
#include "unsorted/tSpriteCntl.h"
#include "Tiger/tStream.h"

// HYPOTHESIS: the elements' type; writes a vector, its length first, and returns the stream.
// FUNCTION: STARFLEETOP 0x00685090
tStream& fn_00685090( tStream& s, const std::vector<void*>& v )
{
	unsigned long n = v.size();
	s << n;
	for ( unsigned long i = 0; i < n; i++ )
		s << (unsigned long)v[ i ];
	return s;
}

class tCoopThread;

// HYPOTHESIS: the reader beside tStream::operator<<( unsigned long ), inline as that one is; the exe
// has no copy of it.
inline tStream& operator>>( tStream& s, unsigned long& v )
{
	s.fn_slot2( &v, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		( (unsigned short*)&v )[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		( (unsigned short*)&v )[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s;
}

// HYPOTHESIS: the elements' type; reads a vector, its length first, and returns the stream.
// MATCH-ONLY: the casts name the folded _Construct (0x006727e0), size (0x00677940) and insert
// (0x0071b780) by their one symbol each.
// FUNCTION: STARFLEETOP 0x00685140
tStream& fn_00685140( tStream& s, std::vector<void*>& v )
{
	unsigned long n;
	unsigned long value;
	s >> n;
	v.clear();
	( (std::vector<tCoopThread*>&)v ).reserve( n );
	for ( unsigned long i = 0; i < n; i++ )
	{
		s >> value;
		( (std::vector<unsigned long>&)v ).push_back( value );
	}
	return s;
}

// FUNCTION: STARFLEETOP 0x006852a0
class tStream& tSpriteCntl::fn_006852a0( class tStream& s )
{
	fn_00685140( fn_00685140( fn_00685140( s, field_08 ), field_18 ), field_28 );
	return s;
}
