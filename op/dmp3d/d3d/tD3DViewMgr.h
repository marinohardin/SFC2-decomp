//	tD3DViewMgr.h: tD3DViewMgr, the Direct3D view (name from RTTI).
// Evidence:  class (original file unknown)

#ifndef tD3DViewMgr_h
#define tD3DViewMgr_h 1

#include <windows.h>

#include "unsorted/tView3DExt.h"
#include "unsorted/tD3DViewSurfMgr.h"

// The texture types the texture unit (dmp3d/d3d/d3dViewMgr_Tex.cpp) declares for itself.
struct HWND__;
struct _GUID;
struct _DDSURFACEDESC2;
struct _DDPIXELFORMAT;
struct IDirectDraw4;
class CD3DFramework;
struct tDDraw;
class tTexFace;
struct tTexFormat;
struct tTexSlot;
struct tTexNode;
struct IDirect3DTexture2;
enum eBlendFactor;    // one bit each, 0x1 to 0x400 (0x0069e700); the enumerators' names are not known

// HYPOTHESIS: the Direct3D device at +0x7f64, used through its C interface (explicit this
// argument, stdcall slots); only the slots 0x0069e490, 0x006a8860 and 0x006ab380 call are named.
struct tD3DViewMgr_Dev;

struct tD3DViewMgr_DevVtbl
{
	void *slots[8];
	long (__stdcall *EnumTextureFormats)(tD3DViewMgr_Dev *dev, long (__stdcall *callback)(_DDPIXELFORMAT *, void *), void *data);    // +0x20
	long (__stdcall *BeginScene)(tD3DViewMgr_Dev *dev);    // +0x24
	long (__stdcall *EndScene)(tD3DViewMgr_Dev *dev);    // +0x28
	void *slots_2c[11];
	long (__stdcall *SetState)(tD3DViewMgr_Dev *dev, int what, int value);
	void *slots_5c[5];
	long (__stdcall *DrawPrimitive)(tD3DViewMgr_Dev *dev, int type, unsigned long format, void *vertices, unsigned long count, unsigned long flags);    // +0x70
	long (__stdcall *DrawIndexedPrimitive)(tD3DViewMgr_Dev *dev, int type, unsigned long format, void *vertices, unsigned long count, unsigned short *indices, unsigned long indexCount, unsigned long flags);    // +0x74
	void *slots_78[8];
	long (__stdcall *SetTexture)(tD3DViewMgr_Dev *dev, unsigned long stage, IDirect3DTexture2 *texture);    // +0x98
};

struct tD3DViewMgr_Dev
{
	tD3DViewMgr_DevVtbl *vtbl;
};

// The vtable is 0x007b8d4c. It extends tView3DExt's (slot 4 is tView3DExt's mSetDriver,
// 0x006aa6d0), as its sibling tSWView3D's does, and its own members start where tView3DExt
// ends (0x1f4c). The overrides declared here are those whose SDK symbols agree with the
// signature tView3D gives the slot; the SDK names the others too (mAddRef 0x0069e2a0, mDispose
// 0x0069e2b0, mBlendFunc 0x0069e700, mGetDstBlendCaps 0x0069e9b0) but
// tView3D declares those slots with other placeholder signatures; mCreateTexture is fn_006a8930.
// The size is 0x8010, the allocation the view's creator makes (tView3DExt.h).
class tD3DViewMgr : public tView3DExt {
public:
	// The vertices and indices waiting to be drawn, at +0x1f4c. The class and its method are the
	// SDK symbol of 0x006ab380 (?mRealFlush@tD3DBatch@tD3DViewMgr@@IAEXXZ), which places the
	// members from +0x1b00 on; the size ends where the surface manager at +0x3c10 starts.
	class tD3DBatch
	{
	protected:
		void mRealFlush();    // 0x006ab380, draws what is waiting and empties the batch

		// mSetPolygonMode (0x0069e490) calls it. HYPOTHESIS: the original's access path is not known.
		friend class tD3DViewMgr;

	public:
		tD3DBatch();    // inline in unsorted/tD3DViewMgr.cpp

		char				field_0000[0x1b00];    // vertices of 0x20 bytes (0x1c4, a transformed and lit vertex)
		unsigned short		field_1b00[0xd8];    // HYPOTHESIS: the indices; the count is the space before the next member
		int					field_1cb0;    // the number of vertices
		int					field_1cb4;    // the number of triangles (three indices each)
		void				*field_1cb8;    // mRealFlush points it at field_0000
		int					field_1cbc;    // the primitive type: 1 points, 4 triangles, -1 none
		tD3DViewMgr_Dev		*field_1cc0;    // the device
	};

	tD3DViewMgr();    // inline in unsorted/tD3DViewMgr.cpp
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
	virtual unsigned char mEnumTextureFormats(unsigned char (*callback)(const tGLPixFmt &, void *), void *context);    // 0x006a8900

	// tView3DExt declares the slots up to +0x184, the last one pure.
	virtual bool vfunction98(int, int, int, unsigned char);    // +0x184
	virtual void vfunction99();    // +0x188
	virtual void vfunction100();    // +0x18c
	virtual void vfunction101();    // +0x190, called at the end of mInitD3D

	// HYPOTHESIS: the slots of these five are not known (tView3D declares them, if at all, with
	// placeholder signatures); declared last so that no known slot moves.
	virtual const char *mGetView3DName();    // 0x0069d3a0
	virtual unsigned char mEnableLuminanceTexturing(unsigned char);    // 0x0069dcb0
	virtual unsigned long mGetDstBlendCaps();    // 0x0069e9b0
	virtual unsigned char mSinglePassMultiTexturing() const;    // 0x0069f260
	virtual unsigned long mGetTexturingCaps() const;    // 0x0069f270

	// HYPOTHESIS: the slot +0xa4, which tView3D declares as vfunction42(int, int); name and
	// signature are the SDK's symbol. Declared here so that no known slot moves.
	virtual unsigned char mBlendFunc(eBlendFactor, eBlendFactor);    // 0x0069e700

	virtual unsigned long mGetSrcBlendCaps();    // +0xa8 0x0069e940
	// HYPOTHESIS: the SDK's parameter (int) differs from tView3D's at this slot, +0x14c (long).
	virtual tGLSurface *mGetTexture(int);    // 0x006a8e20
#ifdef tView3D_multipass_textures	// MATCH-ONLY: seen by the unit that defines it (unsorted/fn_0069D000.cpp)
	// Names and signatures from the SDK's symbols. HYPOTHESIS: mSetupTexture is the slot +0xd4
	// that tView3D declares as vfunction54 (it is called with the same 0, 1 and 2), and
	// mTestLuminanceTexturing is vfunction101 above; declared here so that no known slot moves.
	virtual void mSetupTexture(eMultipassTextures) const;    // 0x0069dcd0
	virtual void mTestLuminanceTexturing();    // 0x0069ddf0
#endif

	// MATCH-ONLY: the original's is probably virtual (a void * return, as tSWView3D's mDispose);
	// declared non-virtual to add no slot.
	void		*mDispose();    // 0x0069e2b0
	tDDraw		*fn_0069d3e0( void );
	tTexFace	*fn_006a8930( int index, tTexFormat *fmt, int width, int height, unsigned char *palette );

protected:
#ifdef tD3DViewMgr_draw_slots	// MATCH-ONLY: seen by the unit that defines it (unsorted/fn_006AB000.cpp)
	// Name and signature from the SDK's symbol. HYPOTHESIS: it is the slot +0x184 that tView3DExt
	// declares as vfunction98; declared here so that no known slot moves.
	virtual unsigned char mDrawPolygon( int count, int texture, int texture2, unsigned char reversed );    // 0x006ab410
	// Likewise, the slot +0x188 (vfunction99).
	virtual unsigned char mDrawLine( int texture );    // 0x006ab830
	// Likewise, the slot +0x18c (vfunction100).
	virtual unsigned char mDrawPoints( int texture, int count );    // 0x006aba70
#endif

	// Members the virtuals call (SDK symbols, protected and not virtual).
	// MATCH-ONLY: throw() keeps the unwind state that 0x0069f020, which expands the constructor,
	// does not store.
	void mResetDataMembers() throw();    // 0x0069d2b0
	unsigned char mChooseFullscreen(HWND__ *, _GUID **, _GUID **, _DDSURFACEDESC2 **, unsigned long, unsigned long, unsigned long);    // 0x006aae20
	unsigned char mChooseWindowed(HWND__ *, _GUID **, _GUID **);    // 0x006aa7a0
	unsigned char mInitD3D(HWND__ *, _GUID *, _GUID *, _DDSURFACEDESC2 *, unsigned char, unsigned char);    // 0x0069d3f0
	void mInitView3D(const tGLRectI *);    // 0x0069df50
	void mDoneD3D();    // 0x0069e040
	long mEnumTexFmtsCallback( const _DDPIXELFORMAT &format );    // 0x006a85f0
	static long __stdcall _mEnumTexFmtsCallback(_DDPIXELFORMAT *, void *);    // 0x006a8740
	unsigned char mInitTextures();    // 0x006a8770
	unsigned char mRestoreTextures();    // 0x006a93a0
	void mDoneTextures();    // 0x006a87a0
	unsigned char mSetCurrentTexture(int, int);    // 0x006a8860

	static long __stdcall mWndProcStub(HWND__ *, unsigned int, unsigned int, long);    // 0x0069ed10
	long __stdcall mWndProc(HWND__ *, unsigned int, unsigned int, long);    // 0x0069ed60
	long InlineHandleMessage(HWND__ *, unsigned int, unsigned int, long);    // HYPOTHESIS: inline in unsorted/tD3DViewMgr.cpp, for mWndProc

	static long (__stdcall *fOldWndProc)(HWND__ *, unsigned int, unsigned int, long);    // 0x00c7c0b4
	static HWND__ *fHWnd;    // 0x00c7c0b8
	static tD3DViewMgr *fTheMgr;    // 0x00c7c0ac, the shared view, created on first use
	friend tView3D *dmpGetD3DView3D();

public:
	tD3DBatch	field_1f4c;    // mSetPolygonMode flushes it first
	tD3DViewSurfMgr	field_3c10;    // the destructor (0x0069f2a0) destroys it (vtable 0x007b8ee4)
	unsigned char	field_3c28;    // mDone (0x0069e270) clears it
	int			field_3c2c;
	int			field_3c30;
	unsigned int	field_3c34;    // the polygon mode mSetPolygonMode returns and sets
	unsigned long	field_3c38;
	unsigned int	field_3c3c;
	unsigned char	field_3c40;
	unsigned char	field_3c41;
	unsigned char	field_3c42;
	long		field_3c44[4];    // a RECT, emptied with SetRect
	CD3DFramework	*field_3c54;    // owned; mDoneD3D deletes it
	// HYPOTHESIS: three D3DDEVICEDESC (0xfc bytes each); +0x84 of the first is then
	// dpcTriCaps.dwTextureCaps.
	union
	{
		char	field_3c58[0xfc];
		struct
		{
			char			field_3c58_pad[0x84];
			unsigned long	flags;    // bit 7 asks for alpha in palettes (0x006a8930)
		};
	};
	char		field_3d54[0xfc];
	char		field_3e50[0xfc];
	int			field_3f4c;
	int			field_3f50;
	unsigned char	field_3f54;
	int			field_3f58;
	int			field_3f5c;
	tTexSlot	*slots[0x1000];    // the texture slots, indexed from 1 (0x006a8930)
	tTexNode	*formats;    // the texture formats, a list (0x006a8930)
	tD3DViewMgr_Dev	*field_7f64;    // mSetPolygonMode sets render state 8 through it
	// HYPOTHESIS: the rest up to the allocated size; only mResetDataMembers' stores are placed.
	_GUID		field_7f68;    // the chosen driver's GUID, copied by mChooseWindowed (0x006aa7a0)
	_GUID		field_7f78;    // the chosen device's GUID, likewise
	char		field_7f88[0x8004 - 0x7f88];
	IDirectDraw4	*field_8004;    // set when mInitD3D sets the display mode itself
	unsigned char	field_8008;
	unsigned char	field_8009;
	int			field_800c;
};

typedef char tD3DViewMgr_size_is_0x8010[ sizeof( tD3DViewMgr ) == 0x8010 ? 1 : -1 ];
typedef char tD3DViewMgr_field_1f4c_is_0x1f4c[ offsetof( tD3DViewMgr, field_1f4c ) == 0x1f4c ? 1 : -1 ];
typedef char tD3DViewMgr_tD3DBatch_size_is_0x1cc4[ sizeof( tD3DViewMgr::tD3DBatch ) == 0x1cc4 ? 1 : -1 ];
typedef char tD3DViewMgr_field_3c10_is_0x3c10[ offsetof( tD3DViewMgr, field_3c10 ) == 0x3c10 ? 1 : -1 ];
typedef char tD3DViewMgr_field_3c34_is_0x3c34[ offsetof( tD3DViewMgr, field_3c34 ) == 0x3c34 ? 1 : -1 ];
typedef char tD3DViewMgr_flags_is_0x3cdc[ offsetof( tD3DViewMgr, flags ) == 0x3cdc ? 1 : -1 ];
typedef char tD3DViewMgr_slots_is_0x3f60[ offsetof( tD3DViewMgr, slots ) == 0x3f60 ? 1 : -1 ];
typedef char tD3DViewMgr_formats_is_0x7f60[ offsetof( tD3DViewMgr, formats ) == 0x7f60 ? 1 : -1 ];
typedef char tD3DViewMgr_field_7f64_is_0x7f64[ offsetof( tD3DViewMgr, field_7f64 ) == 0x7f64 ? 1 : -1 ];

#endif
