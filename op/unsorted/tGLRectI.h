//	tGLRectI.h: tGLRectI, an integer rectangle (name from the SDK's symbols).
// Evidence:  class (original file unknown)

#ifndef tGLRectI_h
#define tGLRectI_h 1

// Four ints: the sprite functions (0x006b70d0 to 0x006b7700) take it by value and clip x to
// [left, right) and y to [top, bottom).
struct tGLRectI
{
	int		left;
	int		top;
	int		right;
	int		bottom;
};
typedef char tGLRectI_size_is_0x10[ sizeof( tGLRectI ) == 0x10 ? 1 : -1 ];

#endif
