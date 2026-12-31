//	fn_006A8000.cpp: texture members of tD3DViewMgr (original file unknown).

#include "dmp3d/d3d/tD3DViewMgr.h"
#include "unsorted/tD3DTexInfo.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tDDTexFmt.h"

// DirectX 6 pixel format flags; the pinned compiler's ddraw.h is DirectX 5.
#define DDPF_LUMINANCE		0x00020000L
#define DDPF_BUMPLUMINANCE	0x00040000L
#define DDPF_BUMPDUDV		0x00080000L

// Adds each palette or RGB format the device lists to the texture formats.
// HYPOTHESIS: the list's nodes are tDDTexFmt; tD3DViewMgr.h has them as tTexNode, which is declared
// only in dmp3d/d3d/d3dViewMgr_Tex.cpp.
// FUNCTION: STARFLEETOP 0x006a85f0
long tD3DViewMgr::mEnumTexFmtsCallback( const _DDPIXELFORMAT &format )
{
	if ( format.dwFlags & ( DDPF_LUMINANCE | DDPF_BUMPLUMINANCE | DDPF_BUMPDUDV ) )
		return DDENUMRET_OK;
	if ( format.dwFourCC != 0 )
		return DDENUMRET_OK;

	if ( format.dwFlags & ( DDPF_PALETTEINDEXED8 | DDPF_RGB ) )
	{
		tDDTexFmt texFmt( format, 0 );
		if ( texFmt.field_0034 && texFmt.field_0038 )
		{
			tDDTexFmt *node = new tDDTexFmt( format, (tDDTexFmt *)formats );
			if ( node )
				formats = (tTexNode *)node;
		}
	}
	return DDENUMRET_OK;
}

// FUNCTION: STARFLEETOP 0x006a8740
long __stdcall tD3DViewMgr::_mEnumTexFmtsCallback( _DDPIXELFORMAT *format, void *data )
{
	if ( format && data )
		return ((tD3DViewMgr *)data)->mEnumTexFmtsCallback( *format );
	return DDENUMRET_OK;
}

// FUNCTION: STARFLEETOP 0x006a8770
unsigned char tD3DViewMgr::mInitTextures()
{
	mDoneTextures();
	bool ok = field_7f64->vtbl->EnumTextureFormats( field_7f64, _mEnumTexFmtsCallback, this ) == 0;
	return ok;
}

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

// FUNCTION: STARFLEETOP 0x006a8860
unsigned char tD3DViewMgr::mSetCurrentTexture( int index, int stage )
{
	tD3DBatch *batch = &field_1f4c;
	if ( batch->field_1cb0 != 0 )
		batch->mRealFlush();

	if ( index == 0 )
	{
		if ( field_7f64->vtbl->SetTexture( field_7f64, field_8009 ? stage : 0, 0 ) == 0 )
			return true;
	}
	else
	{
		unsigned int slot = index - 1;
		if ( slot < 0x1000 )
		{
			tD3DTexInfo *info = (tD3DTexInfo *)slots[slot];
			if ( info && info->field_04 )
			{
				if ( field_7f64->vtbl->SetTexture( field_7f64, field_8009 ? stage : 0, info->field_04 ) == 0 )
					return true;
			}
		}
	}
	return false;
}

// HYPOTHESIS: the list's nodes are tDDTexFmt (see mEnumTexFmtsCallback).
// FUNCTION: STARFLEETOP 0x006a8900
unsigned char tD3DViewMgr::mEnumTextureFormats( unsigned char (*callback)(const tGLPixFmt &, void *), void *context )
{
	for ( tDDTexFmt *node = (tDDTexFmt *)formats; node; node = node->field_5c )
	{
		if ( !callback( *node, context ) )
			break;
	}
	return true;
}
