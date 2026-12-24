// unsorted/fn_005db2da_owner.h

#if !defined( fn_005db2da_owner_h )
#define fn_005db2da_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: tServerListAquisition (unsorted/tServerListAquisition.h) under the name these members
// were claimed with: its constructor (0x005daf4f) makes a callback of 0x005db4c7 on itself, and the
// layouts agree.
class fn_005db2da_owner
{
public:
	bool fn_005db2da();
	void fn_005db4c7( void* unused );

	void*	m_00;
	void*	m_04;
	char	pad08[0x38];
	tOptex	m_40;
	char	pad54[0x08];
	int		m_5c;
};

#endif
