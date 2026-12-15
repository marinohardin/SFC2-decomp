// Unit:      unsorted/tEntity_Astral_Sun.cpp
// Functions: 0x00410c63 to 0x00411166, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Hypermass.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;

// HYPOTHESIS: an entity touching the hypermass: sound event 0x53 for it, then damage of 10000
// from the hypermass's direction with a random seed, through the entity's slot 26.
// FUNCTION: STARFLEETOP 0x00410cea
void tEntity_Astral_Hypermass::vfunction25(tID aID)
{
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24(g_008e1060.mFindID(aID));
	if (entity != NULL)
	{
		g_0084b47c->vfunction7(0x53, fID);
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		tID id = fID;
		entity->vfunction27(id, g_008e1060.fn_004245e1(entity, this), 10000, seed, 0xc);
	}
}
