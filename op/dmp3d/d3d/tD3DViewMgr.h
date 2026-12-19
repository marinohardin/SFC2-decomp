//	tD3DViewMgr.h: tD3DViewMgr, the Direct3D view (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tD3DViewMgr_h
#define tD3DViewMgr_h 1

#include "unsorted/tView3DExt.h"
#include "unsorted/tD3DViewSurfMgr.h"

// The texture types the texture unit (dmp3d/d3d/d3dViewMgr_Tex.cpp) declares for itself.
struct HWND__;
struct _GUID;
struct _DDSURFACEDESC2;
struct tDDraw;
class tTexFace;
struct tTexFormat;
struct tTexSlot;
struct tTexNode;

// HYPOTHESIS: the Direct3D device at +0x7f64, used through its C interface (explicit this
// argument, stdcall slots); only the slot 0x0069e490 calls is named.
struct tD3DViewMgr_Dev;

struct tD3DViewMgr_DevVtbl
{
	void *slots[22];
	long (__stdcall *SetState)(tD3DViewMgr_Dev *dev, int what, int value);
};

struct tD3DViewMgr_Dev
{
	tD3DViewMgr_DevVtbl *vtbl;
};

// HYPOTHESIS: the member at +0x1f4c. The SDK's symbol of 0x006ab380, which mSetPolygonMode
// calls on it, names it tD3DViewMgr::tD3DBatch (mRealFlush); it keeps this name until the
// symbol table's row for 0x006ab380 follows. Only the word mSetPolygonMode tests is placed.
class tD3DViewMgr_Sub
{
public:
	void fn_006ab380();

	char field_0[0x1cb0];
	int field_1cb0;
};

// The vtable is 0x007b8d4c. It extends tView3DExt's (slot 4 is tView3DExt's mSetDriver,
// 0x006aa6d0), as its sibling tSWView3D's does, and its own members start where tView3DExt
// ends (0x1f4c). The overrides declared here are those whose SDK symbols agree with the
// signature tView3D gives the slot; the SDK names the others too (mAddRef 0x0069e2a0, mDispose
// 0x0069e2b0, mBlendFunc 0x0069e700, mGetDstBlendCaps 0x0069e9b0, mCreateTexture 0x006a8930)
// but tView3D declares those slots with other placeholder signatures.
// The size is 0x8010, the allocation the view's creator makes (tView3DExt.h).
class tD3DViewMgr : public tView3DExt {
public:
	virtual ~tD3DViewMgr();    // +0x00 0x0069f280, the body is 0x0069f2a0
	virtual unsigned char mEnumDispModes(fn_0069f510_Callback, void *);    // +0x04 0x0069e150
	virtual unsigned char mInitFullscreen(void *, void *, int, int, const tGLRectI *, unsigned char);    // +0x08 0x0069e160
	virtual unsigned char mInitWindowed(void *, void *, const tGLRectI *, unsigned char);    // +0x0c 0x0069e200
	virtual unsigned char mDone();    // +0x14 0x0069e270
	virtual unsigned long mGetCaps();    // 0x0069d3b0
	virtual unsigned char mBeginScene();    // 0x0069e300
	virtual unsigned char mEndScene();    // 0x0069e3d0
	virtual unsigned int mSetPolygonMode(unsigned int);    // 0x0069e490
	virtual unsigned int mGetPolygonMode();    // 0x0069e510
	virtual unsigned char mSetClearColor(tGLRgbQuad);    // 0x0069faf0
	virtual unsigned char mSetClearColor(unsigned char, unsigned char, unsigned char);    // 0x0069e520
	virtual unsigned char mClear(unsigned char, unsigned char);    // 0x0069fb50
	virtual unsigned char mClear(int, int, int, int, unsigned char, unsigned char);    // 0x0069eaa0
	virtual unsigned char mFlip();    // 0x0069eb90
	virtual unsigned char mIsBlendEnabled();    // 0x0069e670
	virtual unsigned char mBlendEnable(unsigned char);    // 0x0069e680
	virtual unsigned char mEnableGlobalBlend(unsigned char);    // 0x0069e590
	virtual unsigned char mAlphaTestEnable(unsigned char);    // 0x0069e9c0
	virtual unsigned char mEnableZWriteAndTest(unsigned char);    // 0x0069ebf0
	virtual unsigned char mEnableZWrite(unsigned char);    // 0x0069ec60
	virtual unsigned char mEnableZTest(unsigned char);    // 0x0069ecc0
	virtual unsigned char mLoadTexture(int, tGLSurface &, unsigned char, unsigned long);    // 0x006a8e50
	virtual tGLSurfMgr *mGetSurfMgr();    // 0x0069f250

	tDDraw		*fn_0069d6df( void );
	tTexFace	*fn_006a8930( int index, tTexFormat *fmt, int width, int height, unsigned char *palette );

protected:
	// Members the virtuals call (SDK symbols, protected and not virtual).
	void mResetDataMembers();    // 0x0069d2b0
	unsigned char mChooseFullscreen(HWND__ *, _GUID **, _GUID **, _DDSURFACEDESC2 **, unsigned long, unsigned long, unsigned long);    // 0x006aae20
	unsigned char mChooseWindowed(HWND__ *, _GUID **, _GUID **);    // 0x006aa7a0
	unsigned char mInitD3D(HWND__ *, _GUID *, _GUID *, _DDSURFACEDESC2 *, unsigned char, unsigned char);    // 0x0069d3f0
	void mInitView3D(const tGLRectI *);    // 0x0069df50
	void mDoneD3D();    // 0x0069e040
	unsigned char mInitTextures();    // 0x006a8770
	void mDoneTextures();    // 0x006a87a0
	unsigned char mSetCurrentTexture(int, int);    // 0x006a8860

public:
	tD3DViewMgr_Sub	field_1f4c;    // mSetPolygonMode flushes it first
	char		field_3c00[0x3c10 - 0x3c00];
	tD3DViewSurfMgr	field_3c10;    // the destructor (0x0069f2a0) destroys it (vtable 0x007b8ee4)
	unsigned char	field_3c28;    // mDone (0x0069e270) clears it
	char		field_3c29[0x3c34 - 0x3c29];
	unsigned int	field_3c34;    // the polygon mode mSetPolygonMode returns and sets
	char		field_3c38[0x3cdc - 0x3c38];
	unsigned long	flags;    // bit 7 asks for alpha in palettes (0x006a8930)
	char		field_3ce0[0x3f60 - 0x3ce0];
	tTexSlot	*slots[0x1000];    // the texture slots, indexed from 1 (0x006a8930)
	tTexNode	*formats;    // the texture formats, a list (0x006a8930)
	tD3DViewMgr_Dev	*field_7f64;    // mSetPolygonMode sets render state 8 through it
	// HYPOTHESIS: the rest up to the allocated size; no use is placed yet.
	char		field_7f68[0x8010 - 0x7f68];
};

typedef char tD3DViewMgr_size_is_0x8010[ sizeof( tD3DViewMgr ) == 0x8010 ? 1 : -1 ];
typedef char tD3DViewMgr_field_1f4c_is_0x1f4c[ offsetof( tD3DViewMgr, field_1f4c ) == 0x1f4c ? 1 : -1 ];
typedef char tD3DViewMgr_field_3c34_is_0x3c34[ offsetof( tD3DViewMgr, field_3c34 ) == 0x3c34 ? 1 : -1 ];
typedef char tD3DViewMgr_flags_is_0x3cdc[ offsetof( tD3DViewMgr, flags ) == 0x3cdc ? 1 : -1 ];
typedef char tD3DViewMgr_slots_is_0x3f60[ offsetof( tD3DViewMgr, slots ) == 0x3f60 ? 1 : -1 ];
typedef char tD3DViewMgr_formats_is_0x7f60[ offsetof( tD3DViewMgr, formats ) == 0x7f60 ? 1 : -1 ];
typedef char tD3DViewMgr_field_7f64_is_0x7f64[ offsetof( tD3DViewMgr, field_7f64 ) == 0x7f64 ? 1 : -1 ];

#endif
