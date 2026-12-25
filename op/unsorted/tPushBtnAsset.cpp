// Unit:      unsorted/tPushBtnAsset.cpp
// Functions: 0x00679760 to 0x006798e0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tSpriteCntl_stream 1
#include "unsorted/tButtonAsset_dtor.h"
#include "unsorted/fn_006795f0_write.h"

// FUNCTION: STARFLEETOP 0x00679760
tStream& tPushBtnAsset::vfunction5( tStream& s )
{
	// MATCH-ONLY: the original expands tButtonAsset::vfunction5 (0x006795f0) here; the profile
	// does not inline it across units, so its body is written out.
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( s << (unsigned long)field_5C, field_B0 ) << field_EC, field_114 );
	return field_118.fn_006852e0( s );
}
