//	unsorted/fn_005b74b8_owner.h
//
//	The functions of this class are in unsorted/fn_005B7000.cpp.

#if !defined( fn_005b74b8_owner_h )
#define fn_005b74b8_owner_h

#include <vector>
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

class tCampaignInfo;

// HYPOTHESIS: the owner is unknown; a tCampaignInfo behind a single-access wrapper at +0x5f4, guarded
// by the optex at +0x18, is assigned.
class fn_005b74b8_owner
{
public:
	void fn_005b74b8(const tCampaignInfo & a1);
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_005b752d();

	char	pad00[0x18];
	tOptex	m_18;
	char	pad_18[0x5f4 - 0x18 - 0x14];
	tSingleAccessWrapper< std::vector< int > >	m_5f4;
};

#endif
