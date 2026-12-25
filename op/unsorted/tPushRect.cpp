// Unit:      unsorted/tPushRect.cpp
// Functions: 0x006865c0 to 0x006865c0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define fn_tPushRect_cpp 1	// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit

#include "unsorted/tPushRect.h"
#include "unsorted/tButtonAsset.h"

// MATCH-ONLY: the original sign-extends the asset's two shorts, as int results of inline reads.
inline int fn_ReadShort( const short &value ) { return value; }

// FUNCTION: STARFLEETOP 0x006865c0
void tPushRect::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tPushRectAsset *button = dynamic_cast< tPushRectAsset * >( asset );
	if ( button )
	{
		field_34.mSet( 0, 0, fn_ReadShort( button->field_118 ), fn_ReadShort( button->field_11A ) );
		fn_00686220( asset );
		if ( field_e4.mStrLen() )
			fn_00684920( field_e4 );
	}
}
