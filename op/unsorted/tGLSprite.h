//	tGLSprite.h: tGLSprite, a run-length image drawn onto a surface.
//	Names and signatures are the SDK library's symbols; the slots follow the vtable 0x007a1690.
#ifndef tGLSprite_h
#define tGLSprite_h 1

#include "unsorted/tGLPixFmt.h"

class tGLSurface;
struct tGLRectI;

// Size 0x60: the global at 0x00919f00 (constructor 0x004b63c2) holds a sprite and, right after
// it, a tUniFont at +0x60. The game inlines the constructor there, and the destructor in 0x004b6463.
class tGLSprite
{
public:
	tGLSprite() : field_04( (tGLPixFmt::ePixFmtID)0 ) { mResetDataMembers(); }
	virtual ~tGLSprite();    // +0x00 0x004b6447, the body is 0x004b6413

	// Compresses the surface's bits (CompressSprite, 0x006b5ff0) for the given pixel format.
	virtual unsigned char mSetImageData( const tGLPixFmt& pixFmt, tGLSurface *surface, unsigned char param_3, unsigned int param_4 );    // +0x04 0x006a6800
	virtual void mDone();    // +0x08 0x006a67b0
	virtual int mGetRefPtX();    // +0x0c 0x006a6930
	virtual int mGetRefPtY();    // +0x10 0x006a6940
	virtual void mSetRefPt( int x, int y );    // +0x14 0x006a6950
	// VC6 lays an overloaded pair out in reverse: the short form is slot 7, the long one slot 6.
	// The short form calls the long one with the source at 0, 0 and the whole image's size.
	virtual unsigned char mDrawOntoSurface( tGLSurface *surface, const tGLRectI *clip, int x, int y );    // +0x1c 0x006a6970
	virtual unsigned char mDrawOntoSurface( tGLSurface *surface, const tGLRectI *clip, int x, int y, int srcX, int srcY, int width, int height );    // +0x18 0x006a69a0

protected:
	virtual void mResetDataMembers();    // +0x20 0x006a6780

	tGLPixFmt	field_04;
	int		field_40;    // the width, from the surface's bounds
	int		field_44;    // the height
	int		field_48;    // the reference point's x
	int		field_4c;    // and y
	unsigned char	field_50;    // mSetImageData's third argument
	unsigned int	field_54;    // and its fourth
	// Set when field_5c is CompressSprite's buffer: mDone frees that with operator delete, and
	// anything else through its first virtual, a deleting destructor.
	unsigned char	field_58;
	void		*field_5c;    // field_44 row pointers, then the rows
};

// Inline in the original; unsorted/fn_004B63A2.cpp emits the one claimed here.
// FUNCTION: STARFLEETOP 0x004b6447
// FUNCTION: STARFLEETOP 0x004b6413
inline tGLSprite::~tGLSprite()
{
	mDone();
}

typedef char tGLSprite_size_is_0x60[ sizeof( tGLSprite ) == 0x60 ? 1 : -1 ];

#endif // tGLSprite_h
