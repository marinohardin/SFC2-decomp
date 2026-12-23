//	tGLRectI.h: tGLRectI, the integer rectangle of the surfaces and views (a struct: the SDK
//	library's symbols say UtGLRectI, as ?mWidth@tGLRectI@@QBEHXZ at 0x006a2220).

#ifndef tGLRectI_h
#define tGLRectI_h 1

// HYPOTHESIS: the member names; the order is what mWidth (+0x8 less +0x0), mHeight (+0xc less
// +0x4) and tDDSurface::mFillRect's clipping (0x006a7200) read. No constructor is evidenced.
struct tGLRectI
{
	// Never negative. HYPOTHESIS: inline; 0x006a7200 and 0x0069f600 hold expanded copies.
	int mWidth() const { int width = right - left; return width < 0 ? 0 : width; }    // 0x006a2220
	int mHeight() const { int height = bottom - top; return height < 0 ? 0 : height; }    // 0x006a2240

	int left;
	int top;
	int right;
	int bottom;
};

typedef char tGLRectI_size_is_0x10[ sizeof( tGLRectI ) == 0x10 ? 1 : -1 ];

#endif // tGLRectI_h
