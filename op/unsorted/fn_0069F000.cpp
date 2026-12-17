#include "Source/entity/entity_physical.h"

#include "unsorted/tD3DViewSurfMgr.h"

// The class is in unsorted/tD3DViewSurfMgr.h; empty lines keep the line numbers.














// The callee 0x006c9980 is tGLSurfMgr::mDone (SDK symbol; the linker shares its empty body with
// other classes), called directly as a destructor calls a virtual function of its base.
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
	tGLSurfMgr::mDone();
}
