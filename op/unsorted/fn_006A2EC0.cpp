#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

// MATCH-ONLY: see the guard on mByteOutput in the header.
#define STREAM_BASE_WRITER
#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tMouseMgr_Ex.h"

// FUNCTION: STARFLEETOP 0x006a2ec0
tErrInfo::tErrInfo( const char *file, int line, const char *format, ... )
{
	va_list	args;

	sprintf( location, "Line: %5d, Module: %s\n", line, file );
	va_start( args, format );
	vsprintf( message, format, args );
	va_end( args );
}

// FUNCTION: STARFLEETOP 0x006a2f00
void *_dmpMalloc( unsigned int size )
{
	return malloc( size );
}

// FUNCTION: STARFLEETOP 0x006a2f10
void _dmpFree( void *p )
{
	operator delete( p );
}

// HYPOTHESIS: the 3D library's own byte-order flag (C linkage); non-zero reverses the bytes.
extern "C" unsigned char gTigerEndianWord;

// FUNCTION: STARFLEETOP 0x006a2f20
unsigned char tStream_Base::mByteOutput( const void *buffer, unsigned long size )
{
	const unsigned char	*p = (const unsigned char *)buffer;
	int					step;

	if( gTigerEndianWord )
	{
		p += size - 1;
		step = -1;
	}
	else
	{
		step = 1;
	}
	while( size-- > 0 )
	{
		if( !mPut( p, 1 ) )
			return 0;
		p += step;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x006a2f80
unsigned char tStream_Base::mByteInput( void *buffer, unsigned long size )
{
	unsigned char	*p = (unsigned char *)buffer;
	int				step;

	if( gTigerEndianWord )
	{
		p += size - 1;
		step = -1;
	}
	else
	{
		step = 1;
	}
	while( size-- > 0 )
	{
		if( !mGet( p, 1 ) )
			return 0;
		p += step;
	}
	return 1;
}

// HYPOTHESIS: an inline helper of the rectangle, as in unsorted/tGLSurface.cpp.
static inline bool InlineIsEmpty(const tGLRectI &rect)
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

// Copies the part of source at x, y to rect of dest, clipped to dest's bounds.
// FUNCTION: STARFLEETOP 0x006a2fe0
unsigned char tMouseMgr_Ex::mCopyImage(const tGLRectI &rect, tGLSurface *dest, tGLSurface *source, unsigned int x, unsigned int y, unsigned char transparent, unsigned int color)
{
	if (InlineIsEmpty(rect))
		return 1;

	const tGLRectI &bounds = dest == m_10 ? *(const tGLRectI *)&m_48 : dest->mGetBounds();
	tGLRectI r;
	r.left = rect.left < bounds.left ? bounds.left : rect.left;
	r.top = rect.top < bounds.top ? bounds.top : rect.top;
	r.right = rect.right > bounds.right ? bounds.right : rect.right;
	r.bottom = rect.bottom > bounds.bottom ? bounds.bottom : rect.bottom;
	if (InlineIsEmpty(r))
		return 1;

	int dx = r.left - rect.left;
	int dy = r.top - rect.top;
	if (transparent)
		return dest->mBltTrans(r, source, x + dx, y + dy, color);
	return dest->mCopyBits(r, source, x + dx, y + dy);
}
