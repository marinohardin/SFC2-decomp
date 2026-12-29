//	fn_00721100_pair.h: the pair the request map of nSwitch::tSwitchDirectory is given.
//	Used by unsorted/fn_00721000.cpp and Switch/SwitchDirectory.cpp.

#if !defined( fn_00721100_pair_h )
#define fn_00721100_pair_h

#include "Common/SmartPtr.h"

class fn_00721100_pair
{
public:
	fn_00721100_pair* fn_00721100( const int32& key, tRefCount* const& object );

	int32		f00;
	tRefCount*	f04;
};

#endif
