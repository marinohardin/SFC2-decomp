#include "unsorted/tBasicFileCache.h"

// The class is in unsorted/tBasicFileCache.h.

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a guarded static of a common header; its object is not known.
// FUNCTION: STARFLEETOP 0x0050b95e
void fn_0050b95e()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0050b96a
tBasicFileCache::tBasicFileCache( void ) throw()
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

// FUNCTION: STARFLEETOP 0x0050ba41
unsigned char tBasicFileCache::mClose( void )
{
	if ( field_0004 )
	{
		// HYPOTHESIS: the block's type has no known name; +0x18 is a byte and +0x1c a count.
		if ( field_0016 )
			*( (unsigned char *) field_0004 + 0x18 ) = 0;
		if ( field_0015 )
			( *(long *)( (char *) field_0004 + 0x1c ) )--;
	}

	field_0004 = 0;
	field_0008 = 0;
	field_000c = 0;
	field_0010 = 0;
	field_0014 = 0;
	field_0016 = 0;
	field_0015 = 0;

	return 1;
}
