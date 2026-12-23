#include "unsorted/twView3DMgrDLL.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/twDLLMgrBase.h"
#include "dmp3d/common/texBmp.h"

// HYPOTHESIS: the name of the global at 0x00c7c190.
extern twDLLMgrBase gDLLMgr;

// 0x006a2f10, the release function behind tBaseItemBag's operator delete. Declared here: in
// texBmp.h it moves the code of mReadPCX (0x006a5f50).
void _dmpFree( void *ptr );

// The last unlock releases the pixel and palette buffers that mLock filled.
// FUNCTION: STARFLEETOP 0x006a6500
unsigned char tTexBmp::mUnlock( void )
{
	if( field_04 == 0 )
		return false;

	field_12c--;
	if( field_12c < 0 )
	{
		field_12c = 0;
		return false;
	}

	if( field_12c == 0 )
	{
		if( field_13c != 0 )
			_dmpFree( (void *)field_13c );
		field_13c = 0;
		if( field_140 != 0 )
		{
			_dmpFree( (void *)field_140 );
			field_140 = 0;
		}
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006a6740
tView3D *twView3DMgrDLL::mFreeView3D( tView3DInfo *pInfo )
{
	twDLLMgrBase::tDLLInfo *dll = (twDLLMgrBase::tDLLInfo *)pInfo->field_010c;

	if( pInfo->field_0108 != 0 )
	{
		pInfo->field_0108->vfunction8();
		pInfo->field_0108 = 0;
	}
	if( dll != 0 )
		gDLLMgr.mFreeInterface( dll );
	return 0;
}
