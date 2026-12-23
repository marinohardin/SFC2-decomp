//	tGLRectI.h: tGLRectI, a rectangle of four ints (the name is in mangled symbols such as
//	?mInitView3D@tD3DViewMgr@@IAEXPBUtGLRectI@@@Z).
#ifndef tGLRectI_h
#define tGLRectI_h 1

// HYPOTHESIS: the field names. tFontDraw clips against the four fields in this order, and
// 0x006a2220 and 0x006a2240 subtract +0x0 from +0x8 and +0x4 from +0xc.
struct tGLRectI
{
	// Never negative: both give 0 when the second edge is before the first.
	int mWidth() const;    // 0x006a2220
	int mHeight() const;    // 0x006a2240

	int left;
	int top;
	int right;
	int bottom;
};

typedef char tGLRectI_size_is_0x10[ sizeof( tGLRectI ) == 0x10 ? 1 : -1 ];

#endif // tGLRectI_h
