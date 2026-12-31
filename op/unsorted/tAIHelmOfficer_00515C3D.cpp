// Unit:      unsorted/tAIHelmOfficer_00515C3D.cpp
// Functions: 0x00515c3d to 0x00515c3d, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/fn_00514f8b_owner.h"

extern tEntityMgr g_008e1060;

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e338; its name is not known.
// FUNCTION: STARFLEETOP 0x00515c1a
// FUNCTION: STARFLEETOP 0x00515c2b
g_0096d858_Owner g_0096e338;

// FUNCTION: STARFLEETOP 0x00515c3d
tAIHelmOfficer::tAIHelmOfficer(int aShipID, tObject_005237dc *aPower)
	: tPriorityPowerRequest((int)aPower),
	  field_0x10(8.0f),
	  field_0x14(31.0f),
	  field_0x18(0),
	  field_0x1c(0),
	  field_0x20(aShipID),
	  field_0x34(-1),
	  field_0x35(false),
	  field_0x38(2.0f),
	  field_0x3c(120.0f),
	  field_0x40(0.0f),
	  field_0x44(false),
	  field_0x50(false),
	  field_0x54(-1),
	  field_0x5c(0),
	  field_0x68(0),
	  field_0x69(false),
	  field_0x7c(0),
	  field_0x80(0.0f, 0.0f, 0.0f),
	  field_0x8c(0.0f, 0.0f, 0.0f),
	  field_0x128(false),
	  field_0x13c(-1),
	  field_0x140(0),
	  field_0x154(false),
	  field_0x155(false),
	  field_0x156(false),
	  field_0x158(-1.0f)
{
	tPhysicalEntity *ship = (tPhysicalEntity *)g_008e1060.fn_0042496f(field_0x20);
	field_0x24 = ship->vfunction14();
	field_0x48 = ship->vfunction55();
	field_0x4c = field_0x48 * field_0x10;
	field_0x148 = -1.0f;
	// MATCH-ONLY: the pointer, set after the counter; indexing from field_0x12c sets it last.
	int i;
	float *timer;
	for (i = 0, timer = &field_0x12c; i < 4; i++, timer++)
	{
		*timer = 0.0f;
		// HYPOTHESIS: the selector's assignment, which the symbol table names on a class of its own.
		((fn_00514f8b_owner *)&field_0x98_array[i])->fn_00514f8b(
			(const fn_00514f8b_owner *)&tObject_00528a11(field_0x20, 0, i, field_0x54, 0));
	}
	field_0x14c = -1;
	field_0x144 = -1.0f;
}
