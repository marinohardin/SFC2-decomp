//	fn_0054b6b4_owner.h
//
#if !defined( fn_0054b6b4_owner_h )
#define fn_0054b6b4_owner_h

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is unknown; it holds a tHexPoint at +0x10, returned by value; tMetaClientMapQueue::fn_0054b6cf sets the same member.
class fn_0054b6b4_owner
{
public:
	tHexPoint fn_0054b6b4() const;

	char	pad00[0x10];
	tHexPoint	m_10;
};

#endif
