//	fn_0054e899_owner.h
//
#if !defined( fn_0054e899_owner_h )
#define fn_0054e899_owner_h

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is unknown; it holds a tHexPoint at +0x18 and returns it by value.
class fn_0054e899_owner
{
public:
	tHexPoint fn_0054e899() const;

	char	pad00[0x18];
	tHexPoint	m_18;
};

#endif
