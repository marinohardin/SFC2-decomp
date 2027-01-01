//	tDDSurfMgr.h: tDDSurfMgr, the DirectDraw surface manager (name from RTTI).
// Evidence:  the assert paths of dmp3d/glsurface/tDDSurfMgr.cpp

#ifndef tDDSurfMgr_h
#define tDDSurfMgr_h 1

#include <windows.h>
#include <ddraw.h>
#include <stddef.h>

#include "unsorted/tDDSurface.h"

class tGLPixFmt;
class tGLSurfMgr;
class tGLSurface;
struct tGLRectI;

// The vtable is 0x007b9820 (18 slots: tGLSurfMgr's 17 and the destructor). Names and signatures
// are the SDK library's symbols at the addresses below. HYPOTHESIS: layout from the offsets the
// functions use; only what they touch is named.
// The class derives from tGLSurfMgr (RTTI). The base is not declared here, because
// unsorted/tSfcApp3d.cpp holds the tree's one declaration of it (a stand-in with placeholder
// slots); until that moves to a header, the base's slots 1 to 4 and its two words are written out
// below, the slots under the base's own names.
class tDDSurfMgr
{
protected:
	virtual void mTrueRelease();    // +0x00 0x006b4fc0

public:
	// The creator (0x006b4fe0) holds the constructor's stores, the call of mResetDataMembers and
	// the store of fMaster, which the destructor clears.
	tDDSurfMgr() : field_0004( 3 ), field_0008( 0 ) { mResetDataMembers(); fMaster = this; }

	virtual int mAddRef();    // +0x04 0x0069f170
	virtual tGLSurfMgr *mDispose();    // +0x08 0x0069f180
	virtual int mRelease();    // +0x0c 0x006a7b00, calls mTrueRelease when the count reaches 0
	virtual int mGetErrorCode();    // +0x10 0x006454b0, returns field_0004 (an enum of tGLSurfMgr's)
	virtual unsigned char mEnumDispModes( unsigned char (*callback)( int, int, int, void * ), void *context );    // +0x14 0x006b35c0
	virtual unsigned char mInitFullScreenFlipping( unsigned int, unsigned int, unsigned int, void *, void *, unsigned int );    // +0x18 0x006b36d0
	virtual unsigned char mInitFullScreenBitBlt( unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void * );    // +0x1c 0x006b3700
	virtual unsigned char mInitWindowed( unsigned int, unsigned int, unsigned int, void *, void * );    // +0x20 0x006b3740
	virtual void mDone();    // +0x24 0x006b37b0, calls tGLSurfMgr::mDone (0x006c9980)
	virtual tGLSurface *mGetFrontBuffer();    // +0x28 0x006b5040
	virtual tGLSurface *mGetBackBuffer();    // +0x2c 0x006b5050
	virtual unsigned char mSwapBuffers( unsigned char );    // +0x30 0x006b38c0
	virtual unsigned char mIsSwapComplete();    // +0x34 0x006b3bb0
	virtual unsigned char mCopyToFront( const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char );    // +0x38 0x006b3a30
	virtual unsigned char mIsCopyComplete();    // +0x3c 0x006b3bb0
	virtual tGLSurface *mCreateSurface( const tGLPixFmt &, unsigned int, unsigned int, unsigned char );    // +0x40 0x006b3bc0
	virtual ~tDDSurfMgr();    // +0x44 0x006b3440, mDone and then fMaster cleared, inline there

protected:
	unsigned char mInit( unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5, unsigned char a6, unsigned char a7, unsigned int a8, void* pWnd, void* a10 );	// 0x006b4090
public:
	bool mSetDisplayMode( int width, int height, int bpp );
	bool mRestoreDisplayMode();
	bool mInitBuffers( int a1 );

protected:
	// MATCH-ONLY: the original compiled this body in the same file before the creator (0x006b4fe0)
	// and so knew that it cannot throw: the creator has no exception frame. The rebuilt units are
	// apart, so the declaration says it.
	void mResetDataMembers() throw();    // 0x006b3360
	unsigned char mInitInterfaces();    // 0x006b3e10
	HRESULT mSetupPalette();    // 0x006b4a50
	unsigned char mPause( unsigned char a1 );    // 0x006b4b10
	void mDDThrow( HRESULT hr, const char* file, int line, const char* format, ... );
	unsigned char mDDCheck( HRESULT hr, const char* file, int line, const char* format, ... );
	static LRESULT CALLBACK mWndProcStub( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam );    // 0x006b4b90
	LRESULT __stdcall fn_006b4be0( HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam );    // called by mWndProcStub
	static HRESULT WINAPI mEnumDisplayModesCallback( DDSURFACEDESC2 *desc, LPVOID context );    // 0x006b3570

	static tDDSurfMgr *fMaster;    // 0x00c7c600
	static HWND fHWnd;    // 0x00c7c604
	static WNDPROC fOldWndProc;    // 0x00c7c610

public:
	// tGLSurfMgr's two words. The error code: 0 when the manager is ready, 3 from the constructor,
	// 4 when an allocation fails.
	int field_0004;
	// The reference count.
	int field_0008;

	char m00c[0x200];
	char m20c[0x200];
	char m40c[0x60c - 0x40c];
	unsigned long fFlag0 : 1;
	unsigned long fFlag1 : 1;
	unsigned long fFlag2 : 1;
	unsigned long fFlag3 : 1;
	unsigned long fFlag4 : 1;
	char m_pad610[0x614 - 0x610];
	int m614;    // mResetDataMembers clears it
	LPDIRECTDRAW fDD;
	LPDIRECTDRAW2 fDD2;
	tDDSurface* m620;
	DDSURFACEDESC2 m624;
	LPDIRECTDRAWSURFACE fDDFront;
	tDDSurface* m6a4;
	DDSURFACEDESC2 m6a8;
	int m724;
	int m728;
	LPDIRECTDRAWSURFACE m72c;
	int m730;
	DWORD fCoopLevel;
	int m738;
	int m73c;
	int m740;
	int m744;
	RECT m748;
	LPDIRECTDRAWPALETTE m758;
	int m75c;    // the pause count (mPause); mResetDataMembers sets it to 1
	int m760;
	int m764;
};

// The creator allocates 0x768 bytes.
typedef char tDDSurfMgr_size_is_0x768[ sizeof( tDDSurfMgr ) == 0x768 ? 1 : -1 ];
typedef char tDDSurfMgr_m00c_is_0xc[ offsetof( tDDSurfMgr, m00c ) == 0xc ? 1 : -1 ];
typedef char tDDSurfMgr_fDD_is_0x618[ offsetof( tDDSurfMgr, fDD ) == 0x618 ? 1 : -1 ];
typedef char tDDSurfMgr_m6a8_is_0x6a8[ offsetof( tDDSurfMgr, m6a8 ) == 0x6a8 ? 1 : -1 ];
typedef char tDDSurfMgr_m758_is_0x758[ offsetof( tDDSurfMgr, m758 ) == 0x758 ? 1 : -1 ];

// 0x006b4fe0: the one manager (0x00c7c614), created on the first call, with a reference added.
tGLSurfMgr *dmpCreateDDSurfMgr();

#endif // tDDSurfMgr_h
