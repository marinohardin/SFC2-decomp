// unsorted/fn_005db910_owner.h

#if !defined( fn_005db910_owner_h )
#define fn_005db910_owner_h

#include <string>

#include "unsorted/tCampaignInfo.h"

struct fn_006cc530_record;

// HYPOTHESIS: a wrapper whose first member is a server entry, followed by a campaign info
// (0x005db873 constructs the member at +4, 0x005db882 destroys it). It may be the class of
// the argument of 0x0046062e, which calls 0x005db919 beside this.
class fn_005db910_owner
{
public:
	fn_005db910_owner();
	fn_005db910_owner( fn_006cc530_record* const& record );
	~fn_005db910_owner();
	// HYPOTHESIS: 0x005db524 gives its result to the campaign info as a text.
	std::string fn_005db88a();
	// HYPOTHESIS: the return type is the one 0x0046062e uses.
	std::string fn_005db8d3();
	unsigned long fn_005db910();
	// 0x005dba35 compares two results as unsigned numbers.
	unsigned long fn_005db919();
	// HYPOTHESIS: whether two entries are the same server.
	bool fn_005db922( fn_005db910_owner& other );
	// HYPOTHESIS: whether this server sorts before the other one.
	bool fn_005dba35( fn_005db910_owner& other );
	// HYPOTHESIS: returns the campaign info, as 0x0046062e uses it.
	tCampaignInfo* fn_0060a827();

	fn_006cc530_record*	m_00;
	tCampaignInfo	m_04;
};

#endif
