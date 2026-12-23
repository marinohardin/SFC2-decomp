#include "unsorted/tGLSprite.h"
#include "unsorted/tGLSurface.h"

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
