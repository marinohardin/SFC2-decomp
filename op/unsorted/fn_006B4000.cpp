#include "dmp3d/glsurface/tDDSurfMgr.h"

// 0x00c7c614: the one manager dmpCreateDDSurfMgr (0x006b4fe0) hands out.
static tDDSurfMgr *gDDSurfMgr;

// FUNCTION: STARFLEETOP 0x006b4b10
unsigned char tDDSurfMgr::mPause( unsigned char a1 )
{
	if (!fFlag4)
		return false;

	if (a1)
	{
		if (++m75c == 1)
		{
			if (fFlag3 && fDD)
				fDD->FlipToGDISurface();
			if (fHWnd)
				InvalidateRect(fHWnd, NULL, FALSE);
		}
	}
	else
	{
		if (--m75c < 0)
		{
			m75c = 0;
			return false;
		}
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006b4fc0
void tDDSurfMgr::mTrueRelease()
{
	delete this;
	gDDSurfMgr = NULL;
}

// FUNCTION: STARFLEETOP 0x006b4fe0
tGLSurfMgr *dmpCreateDDSurfMgr()
{
	if (!gDDSurfMgr)
		gDDSurfMgr = new tDDSurfMgr;
	if (gDDSurfMgr)
		gDDSurfMgr->mAddRef();
	return (tGLSurfMgr *)gDDSurfMgr;
}
