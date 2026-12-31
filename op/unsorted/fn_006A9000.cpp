//	fn_006A9000.cpp: the texture slot's destructor (original file unknown).

#include <windows.h>

#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tD3DTexInfo.h"
#include "Tiger/tvectormath.h"

// Restores the surfaces that were lost; false when one cannot be restored.
// FUNCTION: STARFLEETOP 0x006a93a0
unsigned char tD3DViewMgr::mRestoreTextures()
{
	unsigned char ok = 1;
	for ( int i = 0; i < 0x1000; i++ )
	{
		tD3DTexInfo *info = (tD3DTexInfo *)slots[i];
		if ( info && info->field_00 && info->field_00->IsLost() && info->field_00->Restore() )
			ok = 0;
	}
	return ok;
}

// HYPOTHESIS: a global matrix at 0x00c7c1e8; its name is not known.
// FUNCTION: STARFLEETOP 0x006a93f0
tMatrix g_00c7c1e8;

// FUNCTION: STARFLEETOP 0x006a9410
tD3DTexInfo::~tD3DTexInfo()
{
	mDone();
}
