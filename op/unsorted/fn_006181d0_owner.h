//	fn_006181d0_owner.h: the class STARFLEETOP 0x006181d0 is a member of, and its map.

#ifndef fn_006181d0_owner_h
#define fn_006181d0_owner_h

#include <windows.h>
#include <map>

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the value kept in 0x006181d0's map: a number and a name.
struct fn_006181d0_Entry
{
	long f0;
	fn_0060f640_str f4;
};

typedef std::map< long, fn_006181d0_Entry* > fn_006181d0_map;

// HYPOTHESIS: the owner is not known; 0x00615e00 is a member of it that fills the map.
class fn_006181d0_owner
{
public:
	long fn_006181d0( const fn_0060f640_str& name );
	void fn_00615e00( GUID id, int a );
	char fPad[0x94];
	fn_006181d0_map f94;
};

#endif // fn_006181d0_owner_h
