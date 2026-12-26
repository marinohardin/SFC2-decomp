#include "unsorted/tState_Campaign.h"
#include "unsorted/fn_0045d908_Object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tObject_0092deb4.h"

void fn_0045d942();
bool fn_004d31b2(long arg1, long arg2);
void fn_004d3306(long arg1);

// HYPOTHESIS: a global whose address is passed to fn_004d31ed; its type is not known.
extern char g_00843ed0[];
// The name "systemicons".
extern char g_00843fa4[];

// FUNCTION: STARFLEETOP 0x0045d95d
char *tState_Campaign::vfunction13()
{
	return "campaign";
}

// MATCH-ONLY: 0x0045d908 is claimed on a view of this class, so it is reached through a cast.
// FUNCTION: STARFLEETOP 0x0045d963
bool tState_Campaign::vfunction2()
{
	((fn_0045d908_Object *)this)->fn_0045d908();
	m_1114.fn_0045dece(&m_112c);
	fn_004d31b2((long)g_00843fa4, 0);
	fn_004d3340(g_00843fa4);
	m_0c.m_1100 = 1;
	// HYPOTHESIS: the value at +0x1110 holds a state name, as in fn_0045dc99.
	if (gObject_0092deb4->vfunction27())
		m_1110 = (int)"shipHull";
	else
		m_1110 = (int)vfunction13();
	fn_004d31ed((const char *)m_1110, 1, g_00843ed0, 640, 480);
	m_1130 = false;
	return true;
}

// FUNCTION: STARFLEETOP 0x0045d9ee
bool tState_Campaign::vfunction4()
{
	fn_0045d942();
	fn_004d3306((long)"systemicons");
	m_1114.fn_0045df74(m_1114.mBegin(), m_1114.mEnd());
	return tCampaignState::vfunction4();
}
