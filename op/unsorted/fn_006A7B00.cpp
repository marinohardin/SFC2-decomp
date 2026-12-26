// Unit:      unsorted/fn_006A7B00.cpp
// Functions: 0x006a7b00 to 0x006a7b20, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLSurfMgr.h"
#include "unsorted/tGLSurfMgrSurf.h"

// FUNCTION: STARFLEETOP 0x006a7b00
int tGLSurfMgr::mRelease()
{
	if ( --field_0008 < 0 )
		field_0008 = 0;
	else if ( field_0008 == 0 )
	{
		mTrueRelease();
		return 0;
	}
	return field_0008;
}

// The base makes surfaces in system memory only.
// FUNCTION: STARFLEETOP 0x006a7b20
tGLSurface *tGLSurfMgr::mCreateSurface( const tGLPixFmt &format, unsigned int width, unsigned int height, unsigned char videoMemory )
{
	if ( videoMemory )
	{
		field_0004 = 6;
		return 0;
	}

	if ( !width || !height || !format.field_0034 || !format.field_0038 )
	{
		field_0004 = 0xc;
		return 0;
	}

	tGLSurfMgrSurf *surf = new tGLSurfMgrSurf( format, width, height );
	if ( !surf )
	{
		field_0004 = 4;
		return 0;
	}
	if ( !surf->field_0064 )
	{
		delete surf;
		field_0004 = 2;
		return 0;
	}

	field_0004 = 0;
	return surf;
}
