#include "dmp3d/glsurface/tDDSurfMgr.h"
#include <d3d.h>
#include "dmp3d/glsurface/tDDSurfMgr_inline.h"

// MATCH-ONLY: in view here, so that the deleting destructor this unit emits with the vtable expands
// it, as the claimed one (0x006b3440) does.
inline void tDDSurfMgr::mDone()
{
	TDDSURFMGR_DONE_BODY
}

// 0x00c7c614: the one manager dmpCreateDDSurfMgr (0x006b4fe0) hands out.
static tDDSurfMgr *gDDSurfMgr;

// FUNCTION: STARFLEETOP 0x006b4a50
HRESULT tDDSurfMgr::mSetupPalette()
{
	PALETTEENTRY peColorTable[256];
	int i;

	HDC hdc = GetDC( NULL );
	GetSystemPaletteEntries( hdc, 0, 256, peColorTable );
	ReleaseDC( NULL, hdc );

	if ( fFlag0 )
	{
		for ( i = 1; i < 255; i++ )
			peColorTable[i].peFlags = PC_RESERVED;
		peColorTable[0].peFlags = D3DPAL_READONLY;
		peColorTable[255].peFlags = D3DPAL_READONLY;
	}
	else
	{
		for ( i = 0; i < 10; i++ )
			peColorTable[i].peFlags = D3DPAL_READONLY;
		for ( i = 10; i < 246; i++ )
			peColorTable[i].peFlags = PC_RESERVED;
		for ( i = 246; i < 256; i++ )
			peColorTable[i].peFlags = D3DPAL_READONLY;
	}

	return fDD->CreatePalette( DDPCAPS_8BIT, peColorTable, &m758, NULL );
}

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
