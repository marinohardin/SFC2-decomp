//	tD3DTexInfo.h: tD3DTexInfo, one texture slot of tD3DViewMgr: the DirectDraw surface, its
//	texture interface and the surface wrapper the view hands out.
#ifndef tD3DTexInfo_h
#define tD3DTexInfo_h 1

#include <ddraw.h>
#include <d3d.h>
#include <stddef.h>
#include <string.h>

#include "unsorted/tDDSurface.h"

// The names are the SDK library's symbols (??1tD3DTexInfo@@QAE@XZ at 0x006a9410,
// ?mDone@tD3DTexInfo@@QAEXXZ, which every use inlines). No virtual: tD3DViewMgr::mDoneTextures
// (0x006a87a0) calls the destructor directly and then operator delete. 0x006a8930 allocates 0xf8
// bytes and inlines the constructor: the surface wrapper first, then the two pointers.
class tD3DTexInfo
{
public:
	tD3DTexInfo() { field_00 = 0; field_04 = 0; }
	~tD3DTexInfo();    // 0x006a9410: mDone, inlined, then the wrapper's destructor

	// Inlined in 0x006a87a0, 0x006a8930 and 0x006a9410.
	void mDone()
	{
		if ( field_04 )
		{
			field_04->Release();
			field_04 = 0;
		}
		if ( field_00 )
		{
			field_00->Release();
			field_00 = 0;
		}
		memset( &field_08, 0, sizeof( field_08 ) );
		field_84.fn_006a7760( 0, &field_08, 0 );
	}

	LPDIRECTDRAWSURFACE	field_00;    // 0x006a93a0 asks it IsLost and calls Restore
	IDirect3DTexture2	*field_04;    // 0x006a8930 queries field_00 for it (the id at 0x007bb158)
	DDSURFACEDESC2	field_08;    // the description field_00 was created with (0x006a8930)
	tDDSurface	field_84;    // what 0x006a8930 returns
};

typedef char tD3DTexInfo_size_is_0xf8[ sizeof( tD3DTexInfo ) == 0xf8 ? 1 : -1 ];
typedef char tD3DTexInfo_field_84_is_0x84[ offsetof( tD3DTexInfo, field_84 ) == 0x84 ? 1 : -1 ];

#endif // tD3DTexInfo_h
