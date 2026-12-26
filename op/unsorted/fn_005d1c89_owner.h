//	unsorted/fn_005d1c89_owner.h: the class 0x005d1bbe and 0x005d1c89 are claimed on.
// Evidence:  calls (original name and file unknown)

#if !defined( fn_005d1c89_owner_h )
#define fn_005d1c89_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the request sent below.
class fn_005d1c89_owner
{
public:
	int fn_005d1c89(int a1);
	int fn_005d1bbe();

	char	pad00[0x198];
	tOptex	m_198;
};

#endif
