//	fn_006de3a0_owner.h: a set of addresses in the order they were added.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006de3a0_owner_h
#define fn_006de3a0_owner_h 1

#include <windows.h>
#include <list>
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/fn_006df940_tree.h"

// HYPOTHESIS: a set of addresses that keeps the order they were added in; its class is not known.
class fn_006de3a0_owner
{
public:
	bool fn_006de3a0( const fn_006cf290_object& address );
	void fn_006de4b0( std::list< fn_006cf290_object >& addresses );
	void fn_006de710( const fn_006cf290_object& address );

	char	pad00[0x8];
	bool	m_08;	// HYPOTHESIS: set while the list waits to be shuffled, from 0x006de4b0
	CRITICAL_SECTION	m_0c;
	fn_006df940_tree	m_24;
	std::list< fn_006cf290_object >	m_38;
};

#endif
