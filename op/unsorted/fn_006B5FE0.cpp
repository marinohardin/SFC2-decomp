// Unit:      unsorted/fn_006B5FE0.cpp
// Functions: 0x006b5fe0 to 0x006b5ff0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLSurface.h"

// FUNCTION: STARFLEETOP 0x006b5fe0
int tView3D_GetVersion()
{
	return 3;
}

// Writes the run-length image to the buffer and returns its size; with no buffer it only answers
// the size.
unsigned long _RunLenCompressSprite( void *buffer, const tGLPixFmt& pixFmt, tGLSurface *surface, unsigned char param_4, unsigned int param_5 );    // 0x006b6080

// FUNCTION: STARFLEETOP 0x006b5ff0
void *CompressSprite( const tGLPixFmt& pixFmt, tGLSurface *surface, unsigned char param_3, unsigned int param_4 )
{
	if( !surface->mLock() )
		return 0;

	unsigned long size = _RunLenCompressSprite( 0, pixFmt, surface, param_3, param_4 );
	if( size == 0 )
	{
		surface->mUnlock();
		return 0;
	}

	void *buffer = new char[size];
	if( buffer == 0 )
	{
		surface->mUnlock();
		return 0;
	}

	_RunLenCompressSprite( buffer, pixFmt, surface, param_3, param_4 );
	surface->mUnlock();
	return buffer;
}
