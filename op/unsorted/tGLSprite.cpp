#include "unsorted/tGLSprite.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tGLRectI.h"

// HYPOTHESIS: declared as unsorted/fn_006B5FE0.cpp defines it. The call below shows the real
// parameters: a const tGLPixFmt&, a tGLSurface *, an unsigned char (pushed without a mask) and an
// unsigned int. With those types mSetImageData is exact.
class fn_006b5ff0_surface;
void *CompressSprite( int param_1, fn_006b5ff0_surface *surface, int param_3, int param_4 );    // 0x006b5ff0

// FUNCTION: STARFLEETOP 0x006a6780
void tGLSprite::mResetDataMembers()
{
	field_04.mSetFormatRGB( 0, 0, 0, 0, 0 );
	field_40 = 0;
	field_44 = 0;
	field_48 = 0;
	field_4c = 0;
	field_50 = 0;
	field_54 = 0;
	field_58 = 0;
	field_5c = 0;
}

// FUNCTION: STARFLEETOP 0x006a67b0
void tGLSprite::mDone()
{
	if( field_5c )
	{
		if( field_58 )
			delete[] (char *)field_5c;
		else
			delete (tGLSurface *)field_5c;
		field_5c = 0;
	}
	mResetDataMembers();
}

// FUNCTION: STARFLEETOP 0x006a6800
unsigned char tGLSprite::mSetImageData( const tGLPixFmt& pixFmt, tGLSurface *surface, unsigned char param_3, unsigned int param_4 )
{
	if( !surface )
		return 0;
	if( !surface->mLock() )
		return 0;

	mDone();

	void *data = CompressSprite( (int)&pixFmt, (fn_006b5ff0_surface *)surface, param_3, param_4 );
	if( !data )
		return 0;

	field_5c = data;
	field_04 = pixFmt;
	field_58 = 1;
	const tGLRectI& across = surface->mGetBounds();
	int width = across.right - across.left;
	field_40 = width < 0 ? 0 : width;
	const tGLRectI& down = surface->mGetBounds();
	int height = down.bottom - down.top;
	field_44 = height < 0 ? 0 : height;
	field_50 = param_3;
	field_54 = param_4;

	// CompressSprite leaves offsets from the start of the buffer in the row table.
	int *rows = (int *)data;
	for( int i = 0; i < field_44; i++ )
		rows[i] += (int)data;

	return 1;
}

// FUNCTION: STARFLEETOP 0x006a6950
void tGLSprite::mSetRefPt( int x, int y )
{
	field_48 = x;
	field_4c = y;
}

// FUNCTION: STARFLEETOP 0x006a6970
unsigned char tGLSprite::mDrawOntoSurface( tGLSurface *surface, const tGLRectI *clip, int x, int y )
{
	return mDrawOntoSurface( surface, clip, x, y, 0, 0, field_40, field_44 );
}
