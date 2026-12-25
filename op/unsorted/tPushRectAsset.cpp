// Unit:      unsorted/tPushRectAsset.cpp
// Functions: 0x00679af0 to 0x00679cd0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tButtonAsset_dtor.h"
#include "unsorted/fn_006795f0_write.h"

// FUNCTION: STARFLEETOP 0x00679af0
tStream& tPushRectAsset::vfunction5( tStream& s )
{
	// MATCH-ONLY: the original expands tButtonAsset::vfunction5 (0x006795f0) here; the profile
	// does not inline it across units, so its body is written out.
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( fn_006795f0_write( s, field_5C ), field_B0 ) << field_EC, field_114 );
	s << (unsigned short)field_118 << (unsigned short)field_11A;
	return s;
}
