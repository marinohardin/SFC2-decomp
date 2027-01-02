//	Free and unattributed functions of the 4 KB page at 0x00422000 whose unit is not known.
// Evidence:  page (op/UNITS.tsv); original file unknown.

#include "unsorted/tEntity.h"
#include "unsorted/tEntityControlShip.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tTestEntity.h"

extern tEntityMgr gEntityMgr_008e1060;
extern tEntity *g_008e1090[];

// HYPOTHESIS: whether the ship has done what the entry asks: turned to its heading, reached its
// point, or outlived its target.
// FUNCTION: STARFLEETOP 0x00422939
iTruth tEntityControlShip::fn_00422939(tObject_0042310b_entry *entry)
{
	switch (entry->m_00)
	{
	case 0:
	{
		iTruth done = fn_00422157(entry) == 0;
		return done;
	}
	case 1:
	{
		tTestEntity test;
		test.fRadius = entry->m_04;
		static tObject_0040ce21 marker("Asking for Directions !");
		test.fn_0041089e(&entry->m_08);
		return gEntityMgr_008e1060.mDetectCollision(&test, m_04, kTrue);
	}
	case 2:
	case 3:
	{
		tEntity *target = (entry->m_1c < 0 || entry->m_1c >= 0x4000) ? 0 : g_008e1090[entry->m_1c];
		iTruth done = target == 0;
		return done;
	}
	}
	return kTrue;
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00422a35 _$E3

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

// HYPOTHESIS: at most 32 times a second, and only when the ship's vfunction63 is above 59,
// damages the ship by param_1 with a chance that grows with that value and with param_1.
// FUNCTION: STARFLEETOP 0x00422d13
void tEntityControlShip::fn_00422d13(int param_1)
{
	double now = g_0090bef0;
	if (m_60 == 0.0)
		m_60 = now;
	tPhysicalEntity *ship = (tPhysicalEntity *)m_04;
	float speed = ship->vfunction63();
	if (now >= m_60 + 0.03125 && speed > 59.0f)
	{
		m_60 = now;
		if (g_0090be9c->fn_004105b4() <= (float)((param_1 + 1) * (speed * 0.01) * 0.1))
		{
			static tObject_0040ce21 marker("We scratched the paint!");
			unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
			ship->vfunction27(-1, 0, param_1, seed, 0);
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00422e10 _$E5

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

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00422eda _$E7
