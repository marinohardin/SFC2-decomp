#include <windows.h>
#include <string.h>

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

// Looks for the view DLLs in the default folders, then in a dmp3d folder beside the current one,
// then in \work\dmp3d.
// FUNCTION: STARFLEETOP 0x006a65d0
void twView3DMgrDLL::mActivate( void )
{
	if( !gDLLMgr.mInit( 0, "dmp3dDLL_Release", "dmp3d_*.dll" ) )
	{
		char path[260];
		if( GetCurrentDirectoryA( sizeof( path ) - 1, path ) )
		{
			char *slash = strrchr( path, '\\' );
			if( slash )
			{
				strcpy( slash, "\\dmp3d" );
				if( !gDLLMgr.mInit( path, "dmp3dDLL_Release", "dmp3d_*.dll" ) )
					gDLLMgr.mInit( "\\work\\dmp3d", "dmp3dDLL_Release", "dmp3d_*.dll" );
			}
		}
	}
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
