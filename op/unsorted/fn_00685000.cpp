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

// HYPOTHESIS: reads a vector from the stream and returns the stream.
tStream& fn_00685140( tStream& s, std::vector<void*>& v );

// FUNCTION: STARFLEETOP 0x006852a0
class tStream& tSpriteCntl::fn_006852a0( class tStream& s )
{
	fn_00685140( fn_00685140( fn_00685140( s, field_08 ), field_18 ), field_28 );
	return s;
}
