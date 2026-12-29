// Unit:      unsorted/tBufferStream.cpp
// Functions: 0x0067eb20 to 0x0067eb50, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>
#include "unsorted/tBufferStream.h"

// FUNCTION: STARFLEETOP 0x0067eb20
tStream& tBufferStream::fn_slot2( void* buffer, long size )
{
	memcpy( buffer, field_08, size );
	field_08 += size;
	return *this;
}

// FUNCTION: STARFLEETOP 0x0067eb50
tStream& tBufferStream::fn_slot3( void* buffer, long size )
{
	memcpy( field_08, buffer, size );
	field_08 += size;
	return *this;
}
