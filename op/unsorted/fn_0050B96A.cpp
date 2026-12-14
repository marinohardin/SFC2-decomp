#include "unsorted/tBasicFileCache.h"

// The class is in unsorted/tBasicFileCache.h; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x0050b96a
tBasicFileCache::tBasicFileCache( void )
{
	field_0008 = 0;
	field_0004 = 0;
	field_0010 = 0;
	field_000c = 0;
	field_0015 = 0;
	field_0016 = 0;
	field_0014 = 0;
}

// FUNCTION: STARFLEETOP 0x0050b9a6
unsigned char tBasicFileCache::mSeekCur( long offset )
{
	return mSeekSet( field_0010 + offset );
}

// FUNCTION: STARFLEETOP 0x0050b9b6
unsigned char tBasicFileCache::mSeekEnd( long offset )
{
	return mSeekSet( mFileSize() - offset );
}

// FUNCTION: STARFLEETOP 0x0050b9ce
// FUNCTION: STARFLEETOP 0x0050b9ea
tBasicFileCache::~tBasicFileCache( void )
{
	mClose();
}
