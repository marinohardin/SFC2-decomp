#include <windows.h>
#include <string.h>

#include "unsorted/twView3DMgrDLL.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/twDLLMgrBase.h"
#include "dmp3d/common/texBmp.h"
#include "Tiger/tvectormath.h"

// HYPOTHESIS: the name of the global at 0x00c7c190.
extern twDLLMgrBase gDLLMgr;

// 0x006a2f10, the release function behind tBaseItemBag's operator delete. Declared here: in
// texBmp.h it moves the code of mReadPCX (0x006a5f50).
void _dmpFree( void *ptr );

int tView3D_GetVersion();    // 0x006b5fe0

// The SDK library's symbol of 0x006a66d0.
unsigned char EnumCallback( twDLLMgrBase::tDLLInfo *info, void *data );

// The caller's callback, which EnumCallback calls.
extern unsigned char (*g_00c7c1e4)( tView3DInfo *, void * );
// The names of the DLL's version, information and creation functions.
extern const char *g_00884b30;
extern const char *g_00884b34;
extern const char *g_00884b38;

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

// HYPOTHESIS: a global matrix at 0x00c7c1a0; its name is not known.
// FUNCTION: STARFLEETOP 0x006a6570
tMatrix g_00c7c1a0;

// The exit-time destructor of gDLLMgr. The original's initializer (0x006a6590) is one function;
// this build splits it, so it is not claimed.
// FUNCTION: STARFLEETOP 0x006a65b0 _$E14
twDLLMgrBase gDLLMgr;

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

// FUNCTION: STARFLEETOP 0x006a6680
void twView3DMgrDLL::mDeactivate( void )
{
	gDLLMgr.mDone();
}

// FUNCTION: STARFLEETOP 0x006a6690
unsigned char twView3DMgrDLL::mEnumerate( unsigned char (*param_1)( tView3DInfo *, void * ), void *param_2 )
{
	g_00c7c1e4 = param_1;
	return gDLLMgr.mEnumerate( g_00884b34, EnumCallback, param_2, g_00884b30, tView3D_GetVersion() );
}

// FUNCTION: STARFLEETOP 0x006a66d0
unsigned char EnumCallback( twDLLMgrBase::tDLLInfo *info, void *data )
{
	tView3DInfo *view = (tView3DInfo *)info->field_114;
	if( view != 0 )
	{
		int id = info->field_108;
		view->field_010c = info;
		view->field_0104 = id;
		return g_00c7c1e4( view, data );
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x006a6710
tView3D *twView3DMgrDLL::mCreateView3D( tView3DInfo *pInfo )
{
	tView3D *view = (tView3D *)gDLLMgr.mCreateInterface( g_00884b38, pInfo->field_0104 );
	if( view != 0 )
		pInfo->field_0108 = view;
	return view;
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
