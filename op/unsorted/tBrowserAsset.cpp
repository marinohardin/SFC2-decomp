// Unit:      unsorted/tBrowserAsset.cpp

#include "unsorted/tAsset.h"
#include "unsorted/fn_006795f0_write.h"

// MATCH-ONLY: the original expands the base destructor into this class's; not claimed.
inline tBoundAsset::~tBoundAsset()
{
}

// FUNCTION: STARFLEETOP 0x0067bde0
tStream& tBrowserAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	s << (unsigned short)field_5C << (unsigned short)field_5E;
	fn_006795f0_write( s << field_60, field_88 );
	return s;
}

// FUNCTION: STARFLEETOP 0x0067bf30
// FUNCTION: STARFLEETOP 0x0067bf50
tBrowserAsset::~tBrowserAsset()
{
}
