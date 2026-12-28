// Unit:      unsorted/fn_006A2000.cpp
// Functions: 0x006a2b20 to 0x006a2db0, 7 in op/UNITS.tsv

#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tSysMemSurf.h"

// FUNCTION: STARFLEETOP 0x006a2cf0
const tGLRgbQuad* tSysMemSurf::mGetPalette()
{
	return field_60;
}

// FUNCTION: STARFLEETOP 0x006a2da0
unsigned long tStream_BasicFile::mGetPos( void )
{
	return mFile->mFilePos();
}

// FUNCTION: STARFLEETOP 0x006a2db0
unsigned char tStream_BasicFile::mSetPos( unsigned long position )
{
	return mFile->mSeekSet( position );
}
