#include "dmp3d/glsurface/tDDSurfMgr.h"

// 0x00c7c614: the one manager dmpCreateDDSurfMgr (0x006b4fe0) hands out.
static tDDSurfMgr *gDDSurfMgr;

// FUNCTION: STARFLEETOP 0x006b4fc0
void tDDSurfMgr::mTrueRelease()
{
	delete this;
	gDDSurfMgr = NULL;
}
