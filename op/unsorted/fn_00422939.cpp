//	Free and unattributed functions of the 4 KB page at 0x00422000 whose unit is not known.
// Evidence:  page (op/UNITS.tsv); original file unknown.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the ship's current position; +0x34 is tEntity's fCurrPos.
// MATCH-ONLY: tObject_0042496f declares no members, so the offset is written out.
// FUNCTION: STARFLEETOP 0x00422cba
tPoint3 &tObject_0042496f::fn_00422cba()
{
	return *(tPoint3 *)((char *)this + 0x34);
}

#include "Source/entity/entity_physical.h"
#include "Tiger/tcrandsequence.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/tObject_0040ce21.h"

extern double g_0090bef0;
extern tCRandomSequence g_0090be68;

// HYPOTHESIS: at most 32 times a second, damages the ship by param_1 with a chance of one in
// forty for each point of param_1 plus one.
// FUNCTION: STARFLEETOP 0x00422e11
void tEntityControlShip::fn_00422e11(int param_1)
{
	double now = g_0090bef0;
	if (m_60 == 0.0)
		m_60 = now;
	tPhysicalEntity *ship = (tPhysicalEntity *)m_04;
	if (now >= m_60 + 0.03125)
	{
		m_60 = now;
		if (g_0090be9c->fn_004105b4() <= (float)((param_1 + 1) * 0.025))
		{
			static tObject_0040ce21 marker("We scratched the paint!");
			unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
			ship->vfunction27(-1, 0, param_1, seed, 1);
		}
	}
}
