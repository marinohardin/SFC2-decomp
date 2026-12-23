#include "unsorted/twView3DMgrDLL.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/twDLLMgrBase.h"

// HYPOTHESIS: the name of the global at 0x00c7c190.
extern twDLLMgrBase gDLLMgr;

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
