#include "Source/entity/entity_physical.h"

#include "unsorted/tD3DViewSurfMgr.h"

// The class is in unsorted/tD3DViewSurfMgr.h; empty lines keep the line numbers.














// HYPOTHESIS: the callee 0x006c9980 is tGLSurfMgr::mDone (SDK symbol), the base's virtual called
// directly; the base is not declared in a header yet, so the call is bound to a stand-in slot.
// FUNCTION: STARFLEETOP 0x0069f350
tD3DViewSurfMgr::~tD3DViewSurfMgr()
{
	field_0xc = 0;
	if (field_0x10 != 0)
	{
		field_0x10->vfunction3();
		field_0x10 = 0;
	}
	if (field_0x14 != 0)
	{
		field_0x14->vfunction3();
		field_0x14 = 0;
	}
	((tDynamicMemoryFreeList *)this)->tDynamicMemoryFreeList::vfunction21();
}
