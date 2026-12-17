#include "unsorted/tAIAdmiral.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;
extern tEntity *g_008e1090[];

// FUNCTION: STARFLEETOP 0x0051bf1a
int tAIAdmiral::vfunction18()
{
	return 0x12;
}

// MATCH-ONLY: the original body only runs the member destructors (m_listb8, m_vector98, m_list8c)
// and the tEntity destructor; it is exact (100%) with an empty written body.
// FUNCTION: STARFLEETOP 0x0051bf1e
// MATCH-ONLY: same empty written body; exact (100%).
// FUNCTION: STARFLEETOP 0x0051bf3a
tAIAdmiral::~tAIAdmiral()
{
	// MATCH-ONLY: empty written body; the member destructors are the original's whole body.
}

// FUNCTION: STARFLEETOP 0x0051bf99
bool tAIAdmiral::fn_0051bf99(int aTeam, int aValue)
{
	if (gObject_0090be60->fn_00427581(field_88, aTeam) == 6) {
		field_c4[aTeam] = aValue;
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x0051bfce
int tAIAdmiral::fn_0051bfce(int aTeam)
{
	return field_c4[aTeam];
}

// FUNCTION: STARFLEETOP 0x0051c1f3
void tAIAdmiral::fn_0051c1f3(long aID)
{
	fn_0051c210(g_008e1060.fn_0042496f(aID));
}

// FUNCTION: STARFLEETOP 0x0051c257
tEntity *tAIAdmiral::fn_0051c257(long aID)
{
	tEntity *entity = (aID < 0 || aID >= 0x4000) ? 0 : g_008e1090[aID];
	return (entity != 0 && (entity->fClassification & 0x1000)) ? entity : 0;
}

// FUNCTION: STARFLEETOP 0x0051c5b6
void tAIAdmiral::vfunction3()
{
	if (m_p114 != 0) {
		m_p114->fn_005257b2();
	}
	fn_0051c2a0();
}
