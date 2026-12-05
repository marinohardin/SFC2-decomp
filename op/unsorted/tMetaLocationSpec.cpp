// Unit:      unsorted/tMetaLocationSpec.cpp
// Functions: 0x00529a91 to 0x00529b18, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaLocationSpec.h"

// FUNCTION: STARFLEETOP 0x00529a91
tMetaLocationSpec::tMetaLocationSpec( int32 range, int32 who, int32 object ) :
	fRange( range ),
	fLocationWhoHexFlags( who ),
	fLocationObjectFlags( object )
{
}

// FUNCTION: STARFLEETOP 0x00529abc
tMetaLocationSpec::tMetaLocationSpec( const tMetaLocationSpec& aMetaLocationSpec )
{
	*this = aMetaLocationSpec;
}

// FUNCTION: STARFLEETOP 0x00529af9
tMetaLocationSpec& tMetaLocationSpec::operator= ( const tMetaLocationSpec& aMetaLocationSpec )
{
	if ( this != &aMetaLocationSpec )
	{
		fRange = aMetaLocationSpec.fRange;
		fLocationWhoHexFlags = aMetaLocationSpec.fLocationWhoHexFlags;
		fLocationObjectFlags = aMetaLocationSpec.fLocationObjectFlags;
	}
	return *this;
}
