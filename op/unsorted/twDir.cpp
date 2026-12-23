// tsay.h carries tpart.h, which tFSSession.h needs.
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"

// FUNCTION: STARFLEETOP 0x006210a0
tString &tgVolume::mGetName( void )
{
	return f_04;
}

// FUNCTION: STARFLEETOP 0x006210b0
iTruth tgVolume::operator==( const tgVolume &other ) const
{
	return f_04 == other.f_04;
}

// FUNCTION: STARFLEETOP 0x006210d0
iTruth tgVolume::operator<( const tgVolume &other ) const
{
	return f_04 < other.f_04;
}
