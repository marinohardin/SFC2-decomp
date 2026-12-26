//	unsorted/fn_005c94e7_owner.h
//
//	The function of this class is in unsorted/fn_005C9000.cpp.

#if !defined( fn_005c94e7_owner_h )
#define fn_005c94e7_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a tOptex at +0x14c guards the address of the sub-object it returns.
class fn_005c94e7_owner
{
public:
	char * fn_005c94e7();

	char	pad00[0x7c];
	char	m_7c;
	char	pad7d[0x14c - 0x7d];
	tOptex	m_14c;
};

#endif
