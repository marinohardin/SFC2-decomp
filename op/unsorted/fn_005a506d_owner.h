//	fn_005a506d_owner.h
//
//	The function of this class is in unsorted/fn_005A5000.cpp.
//
#if !defined( fn_005a506d_owner_h )
#define fn_005a506d_owner_h

#include <string>

#include "unsorted/tHexPoint.h"
#include "unsorted/tIdiom.h"

// HYPOTHESIS: the object at +0xd4 of the score relay (0x005a325d returns its address). 0x005a506d
// makes the news text about a hex from a name and the hex point; it returns the tIdiom 0x005a61c0
// takes. 0x005a4eac (unsorted/fn_005A4EAC.cpp) makes the news text of a promotion; 0x0059cf14 calls it
// on the same object.
class fn_005a506d_owner
{
public:
	tIdiom fn_005a4eac( std::string name, std::string rank, long prestige );
	tIdiom fn_005a506d( std::string name, tHexPoint location );
};

#endif
