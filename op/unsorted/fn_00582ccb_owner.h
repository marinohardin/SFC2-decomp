//	unsorted/fn_00582ccb_owner.h
//
//	The functions are in unsorted/fn_00582BCF.cpp.
//
#if !defined( fn_00582ccb_owner_h )
#define fn_00582ccb_owner_h

#include <vector>
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tCampaignInfo.h"

// HYPOTHESIS: the owner is unknown; a tCampaignInfo behind a single-access wrapper at +0x224, guarded
// by the optex at +0x08, is assigned.
class fn_00582ccb_owner
{
public:
	void fn_00582ccb(const tCampaignInfo & a1);
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_00582d40();

	char	pad00[0x08];
	tOptex	m_08;
	char	pad_08[0x224 - 0x08 - 0x14];
	tSingleAccessWrapper< std::vector< int > >	m_224;
};

#endif
