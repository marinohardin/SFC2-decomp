// Unit:      unsorted/fn_00529A4F.cpp
// Functions: 0x00529a4f to 0x00529a4f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"

// The SDK's MissionMatchLocation.h declares this class; only the members these bytes need.
class tMetaLocationSpec : public nDataStore::tStreamable
{
public:
	tMetaLocationSpec();

	virtual	void StreamOut( nDataStore::tOutput& output ) const;
	virtual	void StreamIn( nDataStore::tInput& input );

	int32 fRange;
	int32 fLocationWhoHexFlags;
	int32 fLocationObjectFlags;
};

// The initial values are the SDK's: kAnyTerrainHex for the who flags and kPlayerRaceHex for
// the object flags, as its own source has them.
// FUNCTION: STARFLEETOP 0x00529a4f
tMetaLocationSpec::tMetaLocationSpec() :
	fRange( 0 ),
	fLocationWhoHexFlags( 0x3f ),
	fLocationObjectFlags( 1 )
{
}
