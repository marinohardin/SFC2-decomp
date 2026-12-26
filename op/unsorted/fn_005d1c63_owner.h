//	unsorted/fn_005d1c63_owner.h: the class 0x005d1c63 is claimed on.
// Evidence:  calls (original name and file unknown)

#if !defined( fn_005d1c63_owner_h )
#define fn_005d1c63_owner_h

#include "Common/Thread/Optex.h"

struct fn_006ccb20_record;

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the call on the record at +0x2c.
class fn_005d1c63_owner
{
public:
	void fn_005d1c63(int a1);

	char	pad00[0x2c];
	fn_006ccb20_record *	m_2c;
	char	pad30[0x168];
	tOptex	m_198;
};

#endif
