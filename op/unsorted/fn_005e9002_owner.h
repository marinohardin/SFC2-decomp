//	fn_005e9002_owner.h: two members of the library's vector of tMetaMapNormalHex.

#ifndef fn_005e9002_owner_h
#define fn_005e9002_owner_h 1

#include "unsorted/tMetaMapControl.h"

// MATCH-ONLY: push_back (0x005e9002) and the range erase (0x005e95d1) by names of their own:
// named as the library's, VC6 would emit second copies in the units that call them.
struct fn_005e9002_owner
{
	void fn_005e9002( const tMetaMapNormalHex& value );
	tMetaMapNormalHex* fn_005e95d1( tMetaMapNormalHex* first, tMetaMapNormalHex* last );
};

#endif	// fn_005e9002_owner_h
