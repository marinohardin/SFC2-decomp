// Unit:      unsorted/fn_00686FC0.cpp
// Functions: 0x00686fc0 to 0x00686fc0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tAsset.h"
#include "unsorted/tRectShape.h"

// FUNCTION: STARFLEETOP 0x00686fc0
void tRectShape::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tBoundAsset *bound = dynamic_cast< tBoundAsset * >( asset );
	if ( bound )
		field_34.mSet( 0, 0, bound->field_5C, bound->field_5E );
}
