// Unit:      unsorted/tSliderAsset.cpp
// Functions: 0x0067a760 to 0x0067a8e0, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_006795f0_write.h"
#include "unsorted/tSliderAsset.h"
#include "unsorted/c_00678500_members.h"

// FUNCTION: STARFLEETOP 0x0067a760
tStream& tSliderAsset::vfunction5( tStream& s )
{
	tControlAsset::vfunction5( s );
	fn_006795f0_write( fn_006795f0_write( s, field_B0, field_B2 ), field_B4 ) << field_B8;
	return s;
}

// FUNCTION: STARFLEETOP 0x0067a8c0
// FUNCTION: STARFLEETOP 0x0067a8e0
tSliderAsset::~tSliderAsset()
{
}
