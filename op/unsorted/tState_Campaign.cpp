#include "unsorted/tState_Campaign.h"

void fn_0045d942();
void fn_004d3306(long arg1);

// FUNCTION: STARFLEETOP 0x0045d95d
char *tState_Campaign::vfunction13()
{
	return "campaign";
}

// FUNCTION: STARFLEETOP 0x0045d9ee
bool tState_Campaign::vfunction4()
{
	fn_0045d942();
	fn_004d3306((long)"systemicons");
	m_1114.fn_0045df74(m_1114.mBegin(), m_1114.mEnd());
	return tCampaignState::vfunction4();
}
