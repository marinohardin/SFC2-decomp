// unsorted/fn_005dc089_value.h

#if !defined( fn_005dc089_value_h )
#define fn_005dc089_value_h

#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: a 4-byte key and a tCampaignInfo, as a tree's value.
struct fn_005dc089_value
{
	long m_00;
	tCampaignInfo m_04;
};

#endif
