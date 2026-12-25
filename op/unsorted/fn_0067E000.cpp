// Unit:      unsorted/fn_0067E000.cpp
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tVisGroup.h"
#include "unsorted/tVisGroupAsset.h"
#include "unsorted/tUIStage.h"

extern tMainStage* g_00c690d0;

// FUNCTION: STARFLEETOP 0x0067e340
void tVisGroup::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
	tVisGroupAsset *groupAsset = dynamic_cast< tVisGroupAsset * >( asset );
	if ( asset )
	{
		field_64 = groupAsset->field_BC;
		field_68.fn_0067ed50( groupAsset->field_6C );
		for ( std::vector< c_0067b2b0 >::iterator it = groupAsset->field_5C.begin(); it != groupAsset->field_5C.end(); ++it )
		{
			// HYPOTHESIS: the element's three words after its vftable: an id and a position.
			int id = fn_0067cc50( *(int*) &it->field_04[0] );
			if ( g_00c690d0 )
				g_00c690d0->fn_00674840( id, this, *(int*) &it->field_04[4], *(int*) &it->field_04[8], -1 );
		}
		fn_0067d6a0( 0 );
		// HYPOTHESIS: the children answer slot 39, which only tVisGroup declares so far.
		for ( tVisObject *child = field_24; child; child = child->field_04 )
			( (tVisGroup*) child )->vfunction40();
	}
}
