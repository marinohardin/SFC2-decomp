// Unit:      unsorted/tVisSprite.cpp
// Functions: 0x00685af0 to 0x00685af0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tVisSprite.h"
#include "unsorted/tAsset.h"

// FUNCTION: STARFLEETOP 0x00685af0
void tVisSprite::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	fn_006849d0( asset->field_04 );
}
