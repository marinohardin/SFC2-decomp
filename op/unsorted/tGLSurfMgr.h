//	tGLSurfMgr.h: tGLSurfMgr, the surface manager base (name from the SDK's symbols).
// Evidence:  class (original file unknown)

#ifndef tGLSurfMgr_h
#define tGLSurfMgr_h 1

class tGLPixFmt;
class tGLSurface;
struct tGLRectI;

// The slots and signatures are the SDK library's symbols for the functions in tD3DViewSurfMgr's
// vtable (0x007b8ee4, 17 slots): slots 0 to 4 are this class's own (mTrueRelease 0x0069f160,
// mAddRef 0x0069f170, mDispose 0x0069f180, mRelease 0x006a7b00, mGetErrorCode 0x006454b0, a
// body shared with tListMemberWithHandle), and mCreateSurface has this class's body at 0x006a7b20.
// The signatures of slots 5 to 15 are tD3DViewSurfMgr's overrides of them. The destructor is not
// virtual (tD3DViewSurfMgr's is protected and not virtual in the SDK), so none is declared here.
// HYPOTHESIS: no member is declared: mAddRef and mRelease keep a count and mGetErrorCode returns
// a code, but where they sit is not yet checked against their bodies (tD3DViewSurfMgr declares
// the words +0x04 to +0x14 it uses for now).
class tGLSurfMgr {
public:
	// HYPOTHESIS: the error codes; the enumerators are not known, so none is declared.
	enum eErrCode {
	};

protected:
	virtual void mTrueRelease();    // +0x00 0x0069f160
public:
	virtual int mAddRef();    // +0x04 0x0069f170
	virtual tGLSurfMgr *mDispose();    // +0x08 0x0069f180
	virtual int mRelease();    // +0x0c 0x006a7b00
	virtual eErrCode mGetErrorCode();    // +0x10 0x006454b0
	virtual unsigned char mEnumDispModes(unsigned char (*)(int, int, int, void *), void *);    // +0x14
	// HYPOTHESIS: +0x18 is 0x006b3340 in tD3DViewSurfMgr's vtable; no symbol names it, and its
	// signature is not known.
	virtual void vfunction7();    // +0x18
	virtual unsigned char mInitFullScreenBitBlt(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void *, void *);    // +0x1c
	virtual unsigned char mInitWindowed(unsigned int, unsigned int, unsigned int, void *, void *);    // +0x20
	virtual void mDone();    // +0x24
	virtual tGLSurface *mGetFrontBuffer();    // +0x28
	virtual tGLSurface *mGetBackBuffer();    // +0x2c
	virtual unsigned char mSwapBuffers(unsigned char);    // +0x30
	virtual unsigned char mIsSwapComplete();    // +0x34
	virtual unsigned char mCopyToFront(const tGLRectI &, const tGLRectI &, tGLSurface *, unsigned char);    // +0x38
	virtual unsigned char mIsCopyComplete();    // +0x3c
	virtual tGLSurface *mCreateSurface(const tGLPixFmt &, unsigned int, unsigned int, unsigned char);    // +0x40 0x006a7b20
};

// HYPOTHESIS: the vtable pointer only (see above).
typedef char tGLSurfMgr_size_is_0x4[ sizeof( tGLSurfMgr ) == 0x4 ? 1 : -1 ];

#endif
