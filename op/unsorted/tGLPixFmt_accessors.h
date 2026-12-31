//	tGLPixFmt_accessors.h: reads of a pixel format, for the surface managers' mCreateSurface.

#ifndef tGLPixFmt_accessors_h
#define tGLPixFmt_accessors_h 1

#include "unsorted/tGLPixFmt.h"

// HYPOTHESIS: small accessors of tGLPixFmt that the original inlined; tGLPixFmt.h does not
// declare them and no symbol names them.
inline tGLPixFmt::ePixFmtID PixFmtID(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0034;
}

inline unsigned long PixFmtBits(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0038;
}

inline unsigned long PixFmtMask(const tGLPixFmt &pixFmt, int component)
{
	return pixFmt.field_0004[component].field_0000;
}

inline unsigned char PixFmtIsValid(const tGLPixFmt &pixFmt)
{
	return pixFmt.field_0034 != 0 && pixFmt.field_0038 != 0;
}

#endif // tGLPixFmt_accessors_h
