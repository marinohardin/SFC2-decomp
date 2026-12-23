//	fn_006A8000.cpp: texture members of tD3DViewMgr (original file unknown).

#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tD3DTexInfo.h"
#include "unsorted/tGLPixFmt.h"

// FUNCTION: STARFLEETOP 0x006a87a0
void tD3DViewMgr::mDoneTextures()
{
	for ( int i = 0; i < 0x1000; i++ )
	{
		tD3DTexInfo *info = (tD3DTexInfo *)slots[i];
		if ( info )
		{
			info->mDone();
			delete (tD3DTexInfo *)slots[i];
			slots[i] = 0;
		}
	}

	// HYPOTHESIS: the nodes of the format list are tGLPixFmt (the virtual destructor) with the
	// next node at +0x5c. tTexNode is declared only in dmp3d/d3d/d3dViewMgr_Tex.cpp.
	while ( formats )
	{
		tTexNode *next = *(tTexNode **)( (char *)formats + 0x5c );
		delete (tGLPixFmt *)formats;
		formats = next;
	}
}
