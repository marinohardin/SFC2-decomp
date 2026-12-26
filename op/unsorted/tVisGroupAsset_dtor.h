//	tVisGroupAsset_dtor.h: ~tVisGroupAsset. Include it before any other header.

#ifndef tVisGroupAsset_dtor_h
#define tVisGroupAsset_dtor_h 1

#define c_00678500_shared_calls 1
#include "unsorted/c_00678500_members.h"
#include "unsorted/tVisGroupAsset.h"

// FUNCTION: STARFLEETOP 0x0067b5c0
// FUNCTION: STARFLEETOP 0x0067add0
inline tVisGroupAsset::~tVisGroupAsset()
{
	( (c_00678500_members*)&field_6C )->~c_00678500_members();
}

#endif	// tVisGroupAsset_dtor_h
