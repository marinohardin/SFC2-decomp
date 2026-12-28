// tGLDC: the 0x9c-byte drawing context used by the overlay at 0x0046aa9a.
#ifndef tGLDC_h
#define tGLDC_h 1

#include "Tiger/tUniFont.h"
#include "unsorted/tGLRgbQuad.h"
#include "unsorted/tGLPixFmt.h"

struct tGLRectI;
class tGLSurface;

// SDK names: OP API - R2.1/Scripts/Libraries/dmp3D_MSVCR.lib exports
// ?mGetSurface@tGLDC@@UAEPAVtGLSurface@@XZ, ?mMoveToY@tGLDC@@UAEXH@Z,
// ?mGetClipRect@tGLDC@@UAEABUtGLRectI@@XZ, ?mMoveToX@tGLDC@@UAEXH@Z,
// ?mOpaqueBkgndEnabled@tGLDC@@UAEEXZ and ?mGetTextAlign@tGLDC@@UAEKXZ.
// Their virtual positions follow RTTI vftable 0x007b90cc and its original targets.
class tGLDC
{
public:
	tGLDC();
	virtual ~tGLDC();
	virtual tGLSurface *mSetSurface(tGLSurface *surface);
	virtual tGLSurface *mGetSurface();
	virtual long mGetSurfaceWidth();
	virtual long mGetSurfaceHeight();
	virtual void mSetClipRect(const tGLRectI &rect);
	virtual const tGLRectI &mGetClipRect();
	virtual tUniFont &mFont();
	virtual tGLRgbQuad mSetFgColor(const tGLRgbQuad &color);
	virtual tGLRgbQuad mSetBgColor(const tGLRgbQuad &color);
	virtual tGLRgbQuad mGetFgColor();
	virtual tGLRgbQuad mGetBgColor();
	virtual unsigned char mEnableOpaqueBkgnd(unsigned char enable);
	virtual unsigned char mOpaqueBkgndEnabled();
	virtual unsigned long mGetTextAlign();
	virtual unsigned long mSetTextAlign(unsigned long align);
	virtual void mMoveTo(int x, int y);
	virtual void mMoveToX(int x);
	virtual void mMoveToY(int y);
	virtual void mGetCurrentPosition(int *x, int *y);
	virtual unsigned char mTextOut(int x, int y, const char *text, int count, int flags);
	virtual unsigned char mTextOut(int x, int y, const unsigned short *text, int count, int flags);
	virtual int mDrawText(const char *text, tGLRectI &rect, unsigned long format, int count);
	virtual int mDrawText(const unsigned short *text, tGLRectI &rect, unsigned long format, int count);
	virtual unsigned char mFillRect(const tGLRectI *rect, const tGLRgbQuad *color);
	virtual unsigned char mCopyBits(const tGLRectI &rect, tGLDC &source, int x, int y);

protected:
	unsigned char _mTextOut(unsigned long align, int flags, int x, int y, const void *text, unsigned char wide, int count);

private:
	unsigned long m04;
	unsigned long m08;
	int m0c;
	int m10;
	tGLRgbQuad m14;
	unsigned long m18;    // HYPOTHESIS: the text colour in the surface's own format
	tGLRgbQuad m1c;
	unsigned long m20;    // HYPOTHESIS: the background colour in the surface's own format
	char m24[4];
	tGLSurface *m28;
	tGLPixFmt m2c;
	tUniFont m68;
	char m7c[0x20];    // Requested and effective clip rectangles.
};

typedef char tGLDC_size_is_0x9c[ sizeof( tGLDC ) == 0x9c ? 1 : -1 ];

#endif // tGLDC_h
