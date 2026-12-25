//	fn_00582dab_owner.h
//
//	The functions of this class are in unsorted/fn_00582BCF.cpp.
//
#if !defined( fn_00582dab_owner_h )
#define fn_00582dab_owner_h

#include "Common/Thread/Optex.h"
#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x1f4, guarded by
// the optex at +0x08.
class fn_00582dab_owner
{
public:
	tCurrentTime fn_00582dab();
	void fn_00582d5d( tCurrentTime time );

	char	pad00[0x08];
	tOptex	m_08;
	char	pad_1c[0x1f4 - 0x08 - 0x14];
	tCurrentTime	m_1f4;
};

#endif
