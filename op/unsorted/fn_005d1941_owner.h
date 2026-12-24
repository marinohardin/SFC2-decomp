//	fn_005d1941_owner.h
//
//	The holder of the info server's campaign info.
//
#if !defined( fn_005d1941_owner_h )
#define fn_005d1941_owner_h

#include "Common/Thread/Optex.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the owner is unknown; the optex at +0x198 guards the assignment of the campaign
// info at +0x30.
class fn_005d1941_owner
{
public:
	void fn_005d1941(const tCampaignInfo &a1);

	char	pad00[0x30];
	tCampaignInfo	m_30;
	tOptex	m_198;
};

#endif
