#include "Source/entity/entity_physical.h"

#include "unsorted/tGDISurfMgr.h"
#include "unsorted/tGDISurface.h"
#include "unsorted/tOSDisplayMgr.h"

// The reference 0x00c7c680 (the exe's symbol for it is a tOSDisplayMgr reference).
extern tOSDisplayMgr &gOSDisplayMgr;

// HYPOTHESIS: a file static (0x00c7c5f8), the one manager dmpCreateGDISurfMgr returns.
static tGDISurfMgr *gSurfMgr;

// HYPOTHESIS: inline here so that the destructor in mTrueRelease holds its instructions; the
// original's out-of-line copy is 0x006b2b30. The callee 0x006c9980 is tGLSurfMgr::mDone, bound to
// a stand-in slot until the base is declared in a header.
inline void tGDISurfMgr::mDone()
{
	((tDynamicMemoryFreeList *)this)->tDynamicMemoryFreeList::vfunction21();
	if (fMemDC)
	{
		DeleteDC(fMemDC);
		fMemDC = NULL;
	}
	field_0010 = NULL;
	if (field_000c)
	{
		field_000c->mRelease();
		field_000c = NULL;
	}
	gOSDisplayMgr.mDone();
}

// FUNCTION: STARFLEETOP 0x006b3200
void tGDISurfMgr::mTrueRelease()
{
	delete this;
	gSurfMgr = NULL;
}

// FUNCTION: STARFLEETOP 0x006b3260
tGLSurfMgr *dmpCreateGDISurfMgr()
{
	if (!gSurfMgr)
		gSurfMgr = new tGDISurfMgr;
	if (gSurfMgr)
		gSurfMgr->mAddRef();
	return (tGLSurfMgr *)gSurfMgr;
}
