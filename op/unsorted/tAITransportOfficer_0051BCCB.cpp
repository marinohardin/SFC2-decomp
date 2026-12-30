// Unit:      unsorted/tAITransportOfficer_0051BCCB.cpp
// Functions: 0x0051bccb to 0x0051bccb, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICaptain.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"

extern tEntityMgr g_008e1060;
extern float g_00795bf0;

int fn_00454339(short);

// HYPOTHESIS: works out whether the ship can beam to the target: the distance (+0x14), whether it
// cannot (+0x18), whether the target's shield facing the ship (+0x1c) and the ship's facing the
// target (+0x1d) are up, and the value of the target's weapons against the ship (+0x20).
// FUNCTION: STARFLEETOP 0x0051bccb
void tAITransportOfficer::fn_0051bccb(int aTargetID)
{
	tEntityShip *ship = (tEntityShip *)g_008e1060.fn_0042496f(fShipID);
	tEntityShip *target = (tEntityShip *)g_008e1060.fn_0042496f(aTargetID);
	if (ship && target && !ship->vfunction32() && !target->vfunction32())
	{
		field_0x14 = g_008e1060.mGetDistanceFromEntities(ship, target);
		tTransporterSystem *transporter =
			(tTransporterSystem *)((tShipSystems *)ship->field_ad4)->vfunction88();
		if (transporter && transporter->dc_HasReadyTransporter() && field_0x14 <= 59.999f)
		{
			field_0x18 = 0;

			tAngle direction = g_008e1060.fn_004245e1(target, ship);
			int bits = fn_00454339(direction);
			int shield = 0;
			for (; bits; bits >>= 1)
				shield++;
			shield--;
			if (target->fn_004156b8(shield))
				field_0x1c = true;
			else
				field_0x1c = false;

			bits = fn_00454339(g_008e1060.fn_004245e1(ship, target));
			shield = 0;
			for (; bits; bits >>= 1)
				shield++;
			shield--;
			if (ship->fn_004156b8(shield))
				field_0x1d = true;
			else
				field_0x1d = false;

			fn_004288d1_Object *object = target->fn_004156e3();
			int kind = object->fn_00428bf7(direction);
			field_0x20 = fn_0051a0b1(kind, field_0x14, g_00795bf0, target, ship, 0);
			return;
		}
	}
	field_0x18 = 1;
}
