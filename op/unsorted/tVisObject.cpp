#include "unsorted/tVisObject.h"
#include "unsorted/tAsset.h"

// FUNCTION: STARFLEETOP 0x004c00a8
void tVisObject::vfunction37( tAsset *asset )
{
	field_48 = asset->field_04;
}

// MATCH-ONLY: never called; constructing the class makes VC6 emit its vftable and with it the
// destructor claimed in tVisObject.h (0x004c00d1).
tVisObject* fn_new_vis_object()
{
	return new tVisObject;
}
